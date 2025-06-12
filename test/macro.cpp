// #include <stdio.h>

// #define DEFINE_HASH_TABLE(N, S, E, H) \
// "const unsigned int hash_table_"#N"[] __attribute__((section(\".rodata\"))) = {"#S","#E","#H"};\n"

// #define DEFINE_BINARY_INTEGRITY_CHECK(N) \
// "void binary_integrity_"#N"() {\n\
//     const unsigned int* s   = &hash_table["#N"+0];\n\
//     unsigned long start     = *s;\n\
//     const unsigned int* end = &hash_table["#N"+1];\n\
//     const unsigned int* hash= &hash_table["#N"+2];\n\
//     \n\
//     unsigned int h = 5381;\n\
//     while (start < *end) {\n\
//         h += (h << 5);\n\
//         h ^= *(unsigned char*)start++;\n\
//     }\n\
//     \n\
//     if (h != *hash) {\n\
//         __builtin_trap();\n\
//     }\n\
// }\n"

// int main(){
//     printf(DEFINE_HASH_TABLE(1, 0x1111, 0x2222, 0x3333));
//     printf(DEFINE_BINARY_INTEGRITY_CHECK(1));   
// }

#include <vector>
#include <string>
#include <spdlog/spdlog.h>
#include <spdlog/fmt/ranges.h>

using namespace std;

int main(){
    vector<string> funcs = {"test1", "test2", "test3"};

    spdlog::info("functions: [{}]", fmt::join(funcs, ", "));

    return 0;
}