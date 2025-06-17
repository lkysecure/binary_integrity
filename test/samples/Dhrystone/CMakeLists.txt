cmake_minimum_required(VERSION 3.22)
project(Dhrystone)

set(CMAKE_C_COMPILER /usr/lib/llvm-13/bin/clang)

# LLVM IR Utility 사용
list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/cmake")
include(LLVMIRUtil)

# 실행 파일 생성 경로를 본 CMakeLists.txt 파일이 위치한 곳으로 설정
set(OUTPUT_DIR ${CMAKE_CURRENT_SOURCE_DIR})

# Dhrystone 소스코드 리스트
set(Dhrystone_SOURCES
        dhry_1.c
        dhry_2.c
)

# 원본 실행 파일 생성
add_executable(Dhrystone_org ${Dhrystone_SOURCES})

# include 디렉터리 설정
target_include_directories(
        Dhrystone_org
        PRIVATE
        .
)

set_target_properties(Dhrystone_org PROPERTIES LINKER_LANGUAGE C)

# 타겟이 Dhrystone 일 경우, 디펜던시 옵션 추가
target_compile_options(Dhrystone_org PRIVATE -DTIME -DDHRY_HZ=100)

# Bit Code 생성
llvmir_attach_bc_target(Dhrystone_bc Dhrystone_org)

# llvm link 수행
llvmir_attach_link_target(Dhrystone_link Dhrystone_bc)

# LLVM Pass 적용
llvmir_attach_opt_pass_target(Dhrystone_opt Dhrystone_link)

# LLVM Pass가 적용된 파일을 대상으로 실행 파일 생성
llvmir_attach_executable(Dhrystone_exe Dhrystone_opt)

