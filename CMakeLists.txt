cmake_minimum_required(VERSION 3.20)
project(RandomBinaryIntegrityPass)

#===============================================================================
# 1. VERIFY LLVM INSTALLATION DIR
# This is just a bit of a sanity checking.
#===============================================================================
set(LT_LLVM_INSTALL_DIR "/usr/lib/llvm-13" CACHE PATH "LLVM installation directory")

# 1.1 Check the "include" directory
set(LT_LLVM_INCLUDE_DIR "${LT_LLVM_INSTALL_DIR}/include/llvm")
if(NOT EXISTS "${LT_LLVM_INCLUDE_DIR}")
message(FATAL_ERROR
  " LT_LLVM_INSTALL_DIR (${LT_LLVM_INCLUDE_DIR}) is invalid.")
endif()

# 1.2 Check that the LLVMConfig.cmake file exists (the location depends on the
# OS)
set(LT_VALID_INSTALLATION FALSE)

# Ubuntu + Darwin
if(EXISTS "${LT_LLVM_INSTALL_DIR}/lib/cmake/llvm/LLVMConfig.cmake")
  set(LT_VALID_INSTALLATION TRUE)
endif()

# Fedora
if(EXISTS "${LT_LLVM_INSTALL_DIR}/lib64/cmake/llvm/LLVMConfig.cmake")
  set(LT_VALID_INSTALLATION TRUE)
endif()

if(NOT ${LT_VALID_INSTALLATION})
  message(FATAL_ERROR
    "LLVM installation directory, (${LT_LLVM_INSTALL_DIR}), is invalid. Couldn't
    find LLVMConfig.cmake.")
endif()

#===============================================================================
# 2. LOAD LLVM CONFIGURATION
#    For more: http://llvm.org/docs/CMake.html#embedding-llvm-in-your-project
#===============================================================================
# Add the location of LLVMConfig.cmake to CMake search paths (so that
# find_package can locate it)
# Note: On Fedora, when using the pre-compiled binaries installed with `dnf`,
# LLVMConfig.cmake is located in "/usr/lib64/cmake/llvm". But this path is
# among other paths that will be checked by default when using
# `find_package(llvm)`. So there's no need to add it here.
list(APPEND CMAKE_PREFIX_PATH "${LT_LLVM_INSTALL_DIR}/lib/cmake/llvm/")

# The way LLVMConfigVersion.cmake is set up, it will only match MAJOR.MINOR
# exactly, even if we do not specify "REQUIRED" in the statement below.
# So we accept any version and do the proper ranged check below.
find_package(LLVM CONFIG)

# We defer the version checking to this statement
if("${LLVM_VERSION_MAJOR}" VERSION_LESS 13)
  message(FATAL_ERROR "Found LLVM ${LLVM_VERSION_MAJOR}, but need LLVM 13 or above")
endif()

message(STATUS "Found LLVM ${LLVM_PACKAGE_VERSION}")
message(STATUS "Using LLVMConfig.cmake in: ${LT_LLVM_INSTALL_DIR}")

message("LLVM STATUS:
  Definitions ${LLVM_DEFINITIONS}
  Includes    ${LLVM_INCLUDE_DIRS}
  Libraries   ${LLVM_LIBRARY_DIRS}
  Targets     ${LLVM_TARGETS_TO_BUILD}"
)

# Set the LLVM header and library paths
include_directories(SYSTEM ${LLVM_INCLUDE_DIRS})
link_directories(${LLVM_LIBRARY_DIRS})
add_definitions(${LLVM_DEFINITIONS})

#===============================================================================
# 3. LLVM-TUTOR BUILD CONFIGURATION
#===============================================================================
# Use the same C++ standard as LLVM does
set(CMAKE_CXX_STANDARD 17 CACHE STRING "")

# Build type
if (NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Debug CACHE
      STRING "Build type (default Debug):" FORCE)
endif()

add_subdirectory(CAT_AR_Configuration)

find_library(
  LIB_BOOST
  NAMES libboost_json.so
  HINTS /usr/local/lib
  REQUIRED
)

add_library(
  RandomBinaryIntegrityPass 
  SHARED
  llvm/src/RandomBinaryIntegrityPass.cpp 
  llvm/src/RandomBinaryIntegrity.cpp
  llvm/src/JsonParser.cpp
)

target_link_libraries(RandomBinaryIntegrityPass "$<$<PLATFORM_ID:Darwin>:-undefined dynamic_lookup>" ${LIB_BOOST})
target_include_directories(RandomBinaryIntegrityPass PRIVATE llvm)

find_package(ZLIB REQUIRED)
find_library(LIB_BFD bfd REQUIRED)
find_library(LIB_DL dl REQUIRED)

llvm_map_components_to_libnames(LLVM_LIBS Core IRReader Support CodeGen Passes)

add_executable(CodeBuilder 
               support/src/CSU_CodeBuilder/CmdLLVM.cpp
               support/src/CSU_CodeBuilder/CodeBuilder.cpp
               support/src/CSU_CodeBuilder/Controller.cpp
               support/src/CSU_CodeBuilder/FunctionExtractor.cpp

               support/src/CSU_HashGenerator/HashGenerator.cpp
               
               support/src/CSU_IntegrityCodeGenerator/IntegrityCodeGenerator.cpp
)
target_link_libraries(CodeBuilder ${LIB_BOOST} ${LLVM_LIBS} ZLIB::ZLIB ${LIB_BFD} ${LIB_DL} CAT-AR_Configuration)
target_include_directories(CodeBuilder PRIVATE .)
target_compile_definitions(CodeBuilder PRIVATE ARCH_X86)
# AArch64 (예: Raspberry Pi 4) 크로스 빌드용 CodeBuilder
# 최종 링크 옵션(--sysroot, -fuse-ld=lld, -no-pie)은 -n 으로 전달한다.
add_executable(CodeBuilder_aarch64
               support/src/CSU_CodeBuilder/CmdLLVM.cpp
               support/src/CSU_CodeBuilder/CodeBuilder.cpp
               support/src/CSU_CodeBuilder/Controller.cpp
               support/src/CSU_CodeBuilder/FunctionExtractor.cpp
               support/src/CSU_HashGenerator/HashGenerator.cpp
               support/src/CSU_IntegrityCodeGenerator/IntegrityCodeGenerator.cpp
)
target_link_libraries(CodeBuilder_aarch64 ${LIB_BOOST} ${LLVM_LIBS} ZLIB::ZLIB ${LIB_BFD} ${LIB_DL} CAT-AR_Configuration)
target_include_directories(CodeBuilder_aarch64 PRIVATE .)
target_compile_definitions(CodeBuilder_aarch64 PRIVATE ARCH_AARCH64)
