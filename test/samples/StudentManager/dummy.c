const unsigned int hash_table_0[] __attribute__((section(".rodata"))) = {0x401830,0x401990,0x29c4171f};
const unsigned int hash_table_1[] __attribute__((section(".rodata"))) = {0x4011b0,0x401280,0x831e90bc};
const unsigned int hash_table_2[] __attribute__((section(".rodata"))) = {0x4013a0,0x4014d0,0xa189e54b};
const unsigned int hash_table_3[] __attribute__((section(".rodata"))) = {0x401650,0x401830,0x3b7b1041};
const unsigned int hash_table_4[] __attribute__((section(".rodata"))) = {0x401280,0x4013a0,0xb0965af7};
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
void binary_integrity_4() {
    const unsigned int* s   = &hash_table_4[0];
    unsigned long start     = *s;
    const unsigned int* end = &hash_table_4[1];
    const unsigned int* hash= &hash_table_4[2];
    
    unsigned int h = 5381;
    while (start < *end) {
        h += (h << 5);
        h ^= *(unsigned char*)start++;
    }
    
    if (h != *hash) {
        __builtin_trap();
    }
}
