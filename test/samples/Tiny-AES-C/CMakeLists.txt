project(Tiny-AES-C)

set(CMAKE_C_COMPILER /usr/lib/llvm-13/bin/clang)

# set(CMAKE_C_FLAGS "--target=aarch64-linux-gnu")
set(CMAKE_C_FLAGS "--target=arm-linux-gnueabihf")

set(SOURCES
        aes.c
        test.c
)

add_executable(
        ${PROJECT_NAME}
        ${SOURCES}
)
