#!/bin/sh

clang -emit-llvm -S binary_integrity.c
clang -emit-llvm -S test.c

llvm-link test.ll binary_integrity.ll -o test_link.bc

opt -load-pass-plugin=/home/kiyoung/workspace/binary_integrity/build/libRandomBinaryIntegrityPass.so -passes="civ:integrity_config=/home/kiyoung/workspace/binary_integrity/test/integrity.json" test_link.bc -o test_opt.bc
clang test_opt.bc -o test_opt
