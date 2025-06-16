#include <stdio.h>
const unsigned int hash_table_0[] __attribute__((section(".rodata"))) = {0x401600,0x401840,0xb3802e9c};
const unsigned int hash_table_1[] __attribute__((section(".rodata"))) = {0x401200,0x4013e0,0xf91c167f};
void binary_integrity_0() {
    const unsigned int* s   = &hash_table_0[0];
    unsigned long start     = *s;
    const unsigned int* end = &hash_table_0[1];
    const unsigned int* hash= &hash_table_0[2];
    
    unsigned int h = 5381;
    printf("s: 0x%08X, e: 0x%08X", *s, *end);
    while (start < *end) {
        printf("%02X ", *(unsigned char*)start);
        h += (h << 5);
        h ^= *(unsigned char*)start++;
    }
    
    printf("hash: 0x%08X\n", h);
    if (h != *hash) {
        __builtin_trap();
    }
}
void binary_integrity_1() {
    const unsigned int* s   = &hash_table_1[0];
    unsigned long start     = *s;
    const unsigned int* end = &hash_table_1[1];
    const unsigned int* hash= &hash_table_1[2];
    
    unsigned int h = 5381;
    printf("s: 0x%08X, e: 0x%08X", *s, *end);
    while (start < *end) {
        printf("%02X ", *(unsigned char*)start);
        h += (h << 5);
        h ^= *(unsigned char*)start++;
    }
    
    printf("hash: 0x%08X\n", h);
    if (h != *hash) {
        __builtin_trap();
    }
}
