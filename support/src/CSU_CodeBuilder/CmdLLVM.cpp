#include <iostream>
#include <cstdio>
#include <memory>
#include <stdexcept>
#include <array>

#include <spdlog/spdlog.h>

#include "support/include/CSU_CodeBuilder/CmdLLVM.h"

namespace coontec {
    LLVM::LLVM(const string &compilerPath, const string& llvmPass)
        : compilerPath(compilerPath),
          llvmPass(llvmPass),
          cmdClang(compilerPath + "/clang"),
          cmdLLVMLink(compilerPath + "/llvm-link"),
          cmdOpt(compilerPath + "/opt"),
          cmdLLVMDis(compilerPath + "/llvm-dis"),
#ifdef ARCH_X86
          cmdLLVMObjdump(compilerPath + "/llvm-objdump"),
          crossCompileOption("")
#endif
#ifdef ARCH_AARCH64
          // sysroot / 링커 / -no-pie 등 링크 옵션은 CodeBuilder -n 으로 전달한다.
          cmdLLVMObjdump(compilerPath + "/llvm-objdump"),
          crossCompileOption("--target=aarch64-linux-gnu")
#endif
#ifdef ARCH_ARM32
          cmdLLVMObjdump("arm-linux-gnueabihf-objdump"),
          crossCompileOption("--target=arm-linux-gnueabihf")
#endif
    {}

    string LLVM::execCmd(const string& cmd) const {
        array<char, 128> buffer{};
        string result;
        shared_ptr<FILE> pipe(popen(cmd.c_str(), "r"), pclose);
        if (!pipe) throw runtime_error("popen() failed!");

        while (fgets(buffer.data(), buffer.size(), pipe.get()) != nullptr) {
            result += buffer.data();
        }

        return result;
    }

    void LLVM::doCmd(const string &cmd) const
    {
        spdlog::debug("cmd: {}", cmd);
        system(cmd.c_str());
    }

    void LLVM::createObj(const string& inFile) const {
        doCmd(this->cmdClang + " -c " + inFile);
    }

    void LLVM::createIR(const string& inFile, const string& outFile) const {
        doCmd(this->cmdClang + " -emit-llvm -S " + inFile + " -o " + outFile);
    }

    void LLVM::createBC(const string& inFile, const string& outFile) const {
        doCmd(this->cmdClang + " " + crossCompileOption + " -emit-llvm -c " + inFile + " -o " + outFile);
    }

    void LLVM::createElf(const string& inFile, const string& outFile, const string& options) const {
        string cmd = this->cmdClang + " " + crossCompileOption + " " + inFile + " -o " + outFile
                + " " + options;
        doCmd(cmd);
    }

    void LLVM::llvmLink(const string& inFiles, const string& outfile) const {
        doCmd(this->cmdLLVMLink + " " + inFiles + " -o " + outfile);
    }

    void LLVM::llvmOpt(const string& integrityConfigJson, 
                       const string& inIr, 
                       const string& outIr) const {
        string cmd = this->cmdOpt + " -load-pass-plugin=" + this->llvmPass + " -passes=\"civ:integrity_config="
                     + integrityConfigJson + "\" -S " + inIr + " -o " + outIr;
        doCmd(cmd);
    }

    void LLVM::llvmDis(const string& inFile, const string& outfile) const {
        doCmd(this->cmdLLVMDis + " " + inFile + " -o " + outfile);
    }

    map<string, string> LLVM::getObjDump(const vector<string>& targets, const string& outFile) const {
        map<string, string> objdump_outputs;

        spdlog::debug("Perform objdump command..");
        for(const auto& target : targets){

#if defined(ARCH_X86) || defined(ARCH_AARCH64)
            string cmd = this->cmdLLVMObjdump + " --disassemble-symbols=";
#else
            string cmd = this->cmdLLVMObjdump + " --disassemble=";
#endif
            cmd.append(target).append(" ").append(outFile);
            string objdump_output = execCmd(cmd);
            objdump_outputs[target] = objdump_output;
        }

        return objdump_outputs;
    }
};
