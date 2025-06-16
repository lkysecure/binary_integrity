cmake_minimum_required(VERSION 3.20)

project(StudentManager)

set(CMAKE_VERBOSE_MAKEFILE ON)

# Set compiler
set(CMAKE_C_COMPILER /usr/lib/llvm-13/bin/clang)

# Set tool install directory
set(PROJECT_INSTALL_DIR /home/kiyoung/bitbucket/cat_integration/install)

# Library 관련 정보 경로
set(ATD_LIB ${PROJECT_INSTALL_DIR}/lib/support/libCSU_AntiDebuggingModule.so)
set(CED_LIB ${PROJECT_INSTALL_DIR}/lib/support/libCSU_CodeDecodingModule.so)
set(RED_LIB ${PROJECT_INSTALL_DIR}/lib/support/libCSU_ResourceDecryptionModule.so)
set(SED_LIB ${PROJECT_INSTALL_DIR}/lib/support/libCSU_StringDecryptionModule.so)
set(WBC_DEC_LIB ${PROJECT_INSTALL_DIR}/lib/wbc/libCSU_WBDecryptionModule_AES_CBC.so)
set(WBC_ENC_LIB ${PROJECT_INSTALL_DIR}/lib/wbc/libCSU_WBEncryptionModule_AES_CBC.so)
set(CONFIG_LIB ${PROJECT_INSTALL_DIR}/lib/config/libCAT-AR_Configuration.so)

# LLVM Pass 관련 정보
set(LLVM_PASS ${PROJECT_INSTALL_DIR}/lib/llvm/libIntegration_LLVM_MainScheduler.so)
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
llvmir_attach_opt_pass_target(${PROJECT_NAME}_opt ${PROJECT_NAME}_bc
                            -load-pass-plugin=${LLVM_PASS}
                            -passes=main:security_json=${JSON}|depth=${DEPTH}|result=result
                            -S
)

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
target_link_options(${PROJECT_NAME} PRIVATE -no-pie)
)