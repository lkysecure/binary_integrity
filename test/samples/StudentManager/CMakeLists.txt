cmake_minimum_required(VERSION 3.20)

project(StudentManager)

set(CMAKE_VERBOSE_MAKEFILE ON)

# Set compiler
set(CMAKE_C_COMPILER /usr/lib/llvm-13/bin/clang)

# Set tool install directory
set(PROJECT_INSTALL_DIR /home/kiyoung/workspace/binary_integrity/build)

# LLVM Pass 관련 정보
set(LLVM_PASS ${PROJECT_INSTALL_DIR}/libRandomBinaryIntegrityPass.so)
set(JSON ${CMAKE_CURRENT_SOURCE_DIR}/security_student.json)
set(DEPTH "0")

# LLVM IR Utility 사용
list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/cmake")
include(LLVMIRUtil)

set(SOURCES StudentManager.c)

add_executable(${PROJECT_NAME}_org ${SOURCES})

set_target_properties(${PROJECT_NAME}_org PROPERTIES LINKER_LANGUAGE C)

# Bit Code 생성
llvmir_attach_bc_target(${PROJECT_NAME}_bc ${PROJECT_NAME}_org)

# LLVM Pass 적용
llvmir_attach_opt_pass_target(${PROJECT_NAME}_opt ${PROJECT_NAME}_bc)

# LLVM Pass가 적용된 파일을 대상으로 실행 파일 생성
llvmir_attach_executable(${PROJECT_NAME}_exe ${PROJECT_NAME}_opt)

target_link_libraries(${PROJECT_NAME}_exe
                        PRIVATE
                        ${ATD_LIB}
                        ${CED_LIB}
                        ${SED_LIB}
                        ${RED_LIB}
                        ${WBC_ENC_LIB}
                        ${WBC_DEC_LIB}
                        ${CONFIG_LIB}
)