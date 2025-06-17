#!/bin/sh

/home/kiyoung/workspace/binary_integrity/build/CodeBuilder \
    -p Dhrystone \
    -w /home/kiyoung/workspace/binary_integrity/test/samples/Dhrystone/build \
    -l /home/kiyoung/workspace/binary_integrity/build/libRandomBinaryIntegrityPass.so \
    -d /home/kiyoung/workspace/binary_integrity/test/samples/Dhrystone/dummy.c \
    -s /home/kiyoung/workspace/binary_integrity/test/samples/Dhrystone/security_dhrystone.json \
    -n ""
