const volatile unsigned int hash_table_0[] __attribute__((section(".rodata"))) = {0x401ee0,0x401f10,0xbde85676};
const volatile unsigned int hash_table_1[] __attribute__((section(".rodata"))) = {0x4024a0,0x402580,0x34918e28};
const volatile unsigned int hash_table_2[] __attribute__((section(".rodata"))) = {0x402580,0x4025e0,0x86cfbe87};
const volatile unsigned int hash_table_3[] __attribute__((section(".rodata"))) = {0x401cd0,0x401d10,0x5478b132};
const volatile unsigned int hash_table_4[] __attribute__((section(".rodata"))) = {0x401cb0,0x401cd0,0x52a59139};
const volatile unsigned int hash_table_5[] __attribute__((section(".rodata"))) = {0x402280,0x4022d0,0xefcd6edb};
void binary_integrity_0() {
    const volatile unsigned int* s   = &hash_table_0[0];
    unsigned long start     = *s;
    const volatile unsigned int* end = &hash_table_0[1];
    const volatile unsigned int* hash= &hash_table_0[2];
    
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
    const volatile unsigned int* s   = &hash_table_1[0];
    unsigned long start     = *s;
    const volatile unsigned int* end = &hash_table_1[1];
    const volatile unsigned int* hash= &hash_table_1[2];
    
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
    const volatile unsigned int* s   = &hash_table_2[0];
    unsigned long start     = *s;
    const volatile unsigned int* end = &hash_table_2[1];
    const volatile unsigned int* hash= &hash_table_2[2];
    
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
    const volatile unsigned int* s   = &hash_table_3[0];
    unsigned long start     = *s;
    const volatile unsigned int* end = &hash_table_3[1];
    const volatile unsigned int* hash= &hash_table_3[2];
    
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
    const volatile unsigned int* s   = &hash_table_4[0];
    unsigned long start     = *s;
    const volatile unsigned int* end = &hash_table_4[1];
    const volatile unsigned int* hash= &hash_table_4[2];
    
    unsigned int h = 5381;
    while (start < *end) {
        h += (h << 5);
        h ^= *(unsigned char*)start++;
    }
    
    if (h != *hash) {
        __builtin_trap();
    }
}
void binary_integrity_5() {
    const volatile unsigned int* s   = &hash_table_5[0];
    unsigned long start     = *s;
    const volatile unsigned int* end = &hash_table_5[1];
    const volatile unsigned int* hash= &hash_table_5[2];
    
    unsigned int h = 5381;
    while (start < *end) {
        h += (h << 5);
        h ^= *(unsigned char*)start++;
    }
    
    if (h != *hash) {
        __builtin_trap();
    }
}
