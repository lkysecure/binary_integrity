#!/bin/bash

clang-13 --target=aarch64-linux-gnu -emit-llvm -S aes.c test.c
llvm-link-13 aes.ll test.ll -o merge.ll

opt-13 -load ../lib/libAntiDebugging.so -enable-new-pm=0 -atd -security_json="./security.json" -depth=0 -S <merge.ll> merge_atd.ll

# opt-13 -load ../lib/libObfuscation.so -enable-new-pm=0 -obf -security_json="./security.json" -depth=0 -S <merge.ll> merge_obfHigh.ll
opt-13 -load ../lib/libObfuscation.so -enable-new-pm=0 -obf -security_json="./security.json" -depth=0 -S <merge.ll> merge_obfLow.ll


clang-13 --target=aarch64-linux-gnu merge.ll -o tiny-aes-c
clang-13 --target=aarch64-linux-gnu merge_atd.ll  -L../lib -lalps_arm -o tiny-aes-c_atd
# clang-13 --target=aarch64-linux-gnu merge_obfHigh.ll  -L../lib -lalps_arm -o tiny-aes-c_obfHigh
clang-13 --target=aarch64-linux-gnu merge_obfLow.ll  -L../lib -lalps_arm -o tiny-aes-c_obfLow
