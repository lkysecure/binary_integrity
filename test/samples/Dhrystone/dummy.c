const unsigned int hash_table_0[] __attribute__((section(".rodata"))) = {0x402180,0x402250,0x44a61536};
const unsigned int hash_table_1[] __attribute__((section(".rodata"))) = {0x401f60,0x401fb0,0xefcd6edb};
const unsigned int hash_table_2[] __attribute__((section(".rodata"))) = {0x402250,0x4022b0,0xecbc3e84};
const unsigned int hash_table_3[] __attribute__((section(".rodata"))) = {0x401b90,0x401bd0,0x5478b132};
void binary_integrity_0() {
    const unsigned int* s   = &hash_table_0[0];
    unsigned long start     = *s;
    const unsigned int* end = &hash_table_0[1];
    const unsigned int* hash= &hash_table_0[2];
    
    unsigned int h = 5381;
    while (start < *end) {
        h += (h << 5);
        h ^= *(unsigned char*)start++;
    }
    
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
    while (start < *end) {
        h += (h << 5);
        h ^= *(unsigned char*)start++;
    }
    
    if (h != *hash) {
        __builtin_trap();
    }
}
void binary_integrity_2() {
    const unsigned int* s   = &hash_table_2[0];
    unsigned long start     = *s;
    const unsigned int* end = &hash_table_2[1];
    const unsigned int* hash= &hash_table_2[2];
    
    unsigned int h = 5381;
    while (start < *end) {
        h += (h << 5);
        h ^= *(unsigned char*)start++;
    }
    
    if (h != *hash) {
        __builtin_trap();
    }
}
void binary_integrity_3() {
    const unsigned int* s   = &hash_table_3[0];
    unsigned long start     = *s;
    const unsigned int* end = &hash_table_3[1];
    const unsigned int* hash= &hash_table_3[2];
    
    unsigned int h = 5381;
    while (start < *end) {
        h += (h << 5);
        h ^= *(unsigned char*)start++;
    }
    
    if (h != *hash) {
        __builtin_trap();
    }
}
