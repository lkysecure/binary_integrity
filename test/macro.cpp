#include <stdio.h>
#include <string>

using namespace std;

#define DEFINE_HASH_TABLE(N, S, E, H) \
"const unsigned int hash_table_$N[] __attribute__((section(\".rodata\"))) = {$S,$E,$H};\n"

#define DEFINE_HASH_TABLE(N, S, E, H) \
sprintf
"const unsigned int hash_table_"N"[] __attribute__((section(\".rodata\"))) = {"#S","#E","#H"};\n"

#define DEFINE_BINARY_INTEGRITY_CHECK(N) \
"void binary_integrity_"#N"() {\n\
    const unsigned int* s   = &hash_table["#N"+0];\n\
    unsigned long start     = *s;\n\
    const unsigned int* end = &hash_table["#N"+1];\n\
    const unsigned int* hash= &hash_table["#N"+2];\n\
    \n\
    unsigned int h = 5381;\n\
    while (start < *end) {\n\
        h += (h << 5);\n\
        h ^= *(unsigned char*)start++;\n\
    }\n\
    \n\
    if (h != *hash) {\n\
        __builtin_trap();\n\
    }\n\
}\n"

int main(){
    string a = "1";
    string b = "0x1111";
    string c = "0x2222";
    string d = "0x3333";

    printf(DEFINE_HASH_TABLE(a, b, c, d));
}
