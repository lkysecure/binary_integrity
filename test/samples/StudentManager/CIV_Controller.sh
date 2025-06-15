#!/bin/sh

/home/kiyoung/workspace/binary_integrity/build/CodeBuilder \
    -p StudentManager \
    -w /home/kiyoung/workspace/binary_integrity/test/samples/StudentManager/build \
    -l /home/kiyoung/workspace/binary_integrity/build/libRandomBinaryIntegrityPass.so \
    -d /home/kiyoung/workspace/binary_integrity/test/samples/StudentManager/dummy.c \
    -s /home/kiyoung/workspace/binary_integrity/test/samples/StudentManager/security_student.json \
    -n ""
