# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## Overview

Random Binary Integrity: an LLVM-13–based tool that injects self-hashing integrity checks into a C program. Each protected function is verified at runtime by a check inlined into a *different*, randomly chosen caller function. If the djb2-style hash of the function's machine-code bytes in `.text` does not match, the program calls `__builtin_trap()`.

## Build

Requirements: LLVM 13 at `/usr/lib/llvm-13` (hardcoded in `CMakeLists.txt` as `LT_LLVM_INSTALL_DIR`, and as `compilerDirPath` in `CodeBuilder.cpp`), Boost.JSON (`libboost_json.so`), Boost.Regex, spdlog, libbfd, zlib. `CAT_AR_Configuration` (the shared security-JSON parser library) is recorded as a gitlink, but there is no `.gitmodules`, so `git submodule update` fails. The directory has to be present on disk already.

```sh
mkdir -p build && cd build
cmake .. && make          # default CMAKE_BUILD_TYPE is Debug
```

This produces two artifacts in `build/`:
- `libRandomBinaryIntegrityPass.so`: the opt plugin, registered under the pipeline name `civ`
- `CodeBuilder`: the driver executable (compiled with `ARCH_X86`)

There is no unit-test suite for this repo; `CAT_AR_Configuration/unittest` belongs to the submodule.

## Running

Scripted: `scripts/build.sh` does a clean rebuild of the tool. `scripts/apply_integrity.sh [-n "-O2"]` then does a clean rebuild of the Dhrystone sample, runs CodeBuilder, and exits non-zero if the log lacks `Code Integrity Success`. Run `scripts/tamper_test.sh [-m pad|mid]` afterwards. It patches one byte per protected function and expects exit 132. `pad` touches only end-of-function alignment padding, so it isolates detection. `mid` flips a mid-function byte, which can crash (139) before the check runs. It exits non-zero only if a tamper went undetected.

End-to-end on the Dhrystone sample manually, which is verified to work:

```sh
cd test/samples/Dhrystone
mkdir -p build && cd build && cmake .. && make Dhrystone_opt   # produces build/llvm-ir/Dhrystone_opt/Dhrystone_link.bc
cd .. && ./CIV_Controller.sh                                   # writes build/llvm-ir/Dhrystone_exe/Dhrystone_exe
```

`CodeBuilder` reads `<workspace>/llvm-ir/<project>_opt/<project>_link.bc`, which only exists if the sample's CMakeLists has an `llvmir_attach_link_target(<P>_link ...)` step before the opt target. Dhrystone has that step. StudentManager does not: its opt target emits `StudentManager.bc`, so `CIV_Controller.sh` fails there unless the link step is added.

To test tamper detection, flip one byte inside a protected function's `[start, end)` range (the ranges are in the generated `dummy.c` hash tables) in the final ELF. The binary should then die with SIGILL (exit 132).

`CodeBuilder` flags: `-p <projectName> -w <sample build dir> -l <pass .so> -d <dummy.c path> -s <security json> -n <extra clang link options>`. Paths in the sample scripts and CMakeLists are absolute and point to `/home/kiyoung/workspace/binary_integrity`.

To run the pass alone (see `test/run.sh`):

```sh
opt -load-pass-plugin=build/libRandomBinaryIntegrityPass.so \
    -passes="civ:integrity_config=<config.json>" in.bc -o out.bc
```

## Architecture

There are two cooperating components, and the pipeline is driven from `CodeBuilder::doCodeIntegrity()` (`support/src/CSU_CodeBuilder/CodeBuilder.cpp`):

1. **Target selection**: the protected functions come from the `binary_integrity.select_mode` section of the security JSON, parsed by the `CAT_AR_Configuration` singleton `ConfigParser`. Mode `user` reads `user_defines`; `all` reads `probability.targets`.
2. **Random mapping**: `createIntegrityVerificationMap` samples as many caller functions as there are targets from all defined functions in the input IR (`FunctionExtractor`). It then shuffles them into a derangement, so no function verifies itself.
3. **Two-pass build**, which is needed because the hash depends on final code addresses:
   - **Dummy pass**: `IntegrityCodeGenerator` writes `binary_integrity_N()` functions plus `hash_table_N[] = {start, end, hash}` tables filled with `0xDEADBEEF`. The program is then built with clang `-c` → llvm-link with the target bitcode → llvm-dis → `opt` with the `civ` pass → clang to an ELF.
   - **Hash**: `HashGenerator` uses libbfd to locate each target symbol in the dummy ELF. It computes the start and end addresses (end = the next function symbol) and the hash of the bytes in between.
   - **Final pass**: it regenerates the check code with the real values and rebuilds through the same pipeline. This only works if the final code layout is identical to the dummy layout, so the generated code must keep the same size and shape in both passes.
4. **The LLVM pass** (`llvm/src/RandomBinaryIntegrity.cpp`): for each `{caller, function}` entry in the config JSON (`llvm/src/JsonParser.cpp`), it inserts `call function()` at the start of `caller`'s entry block. It then inlines every call to the `binary_integrity_*` functions, runs mem2reg on the entry-block allocas, and erases the `binary_integrity_*` definitions from the module.

Intermediate files go to `<workspace>/llvm-ir/<project>_opt/`, named `<project>_link{_merge.bc,_merge.ll,_insert.ll}` plus `config.json`. The final executable goes to `<workspace>/llvm-ir/<project>_exe/<project>_exe`.

## Gotchas

- **`-d <dummy.c>` is overwritten.** `IntegrityCodeGenerator::createIntegrityCodeFile` writes the generated check code back to the dummy path, so the samples' `dummy.c` and `dummy.bc` are tool output, not templates. The code template lives in string constants in `IntegrityCodeGenerator.cpp`. The hash algorithm in that template must stay in sync with `djb2_hash` in `HashGenerator.cpp`.
- **`hash_table_N` must stay `const volatile`.** The two-pass build relies on dummy and real table values changing only `.rodata`, never `.text`. Without `volatile`, building with `-n "-O2"` lets the compiler fold the table contents into the check code. The dummy and final layouts then differ, every hash mismatches, and the untampered binary traps. The same property is what makes protected functions verifying each other (even A↔B cycles) safe.
- **The pass expects the config JSON keys `caller` and `function`**, an array of `{"caller": ..., "function": "binary_integrity_N"}`. `test/integrity.json` uses an older `function`/`integrity` format and will not parse with the current pass.
- The `#ifdef ARCH_ARM32` branch of `doCodeIntegrity` is stale: it calls `doOptPass`, `HashCalculator`, `sortSymbolPriority` and so on, which no longer exist or are commented out. Only `ARCH_X86` builds.
- `IntegrityCheckCodeInsertion::run`'s return value is ignored, and the pass always returns `PreservedAnalyses::none()`. Failures show up only in the spdlog/`errs()` output.
- Code lives in the `coontec` namespace. Comments and log messages are often in Korean.
