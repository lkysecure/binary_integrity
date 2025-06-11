const unsigned int integrity_data[] __attribute__((section(".rodata"))) = {
    0x4000001, 0x4000002, 0x11111111,
    0x4000003, 0x4000004, 0x22222222,
    0x4000005, 0x4000006, 0x33333333,
};

void binary_integrity_1() {
	const unsigned int *s = &integrity_data[0];
	unsigned long start = *s;
    const unsigned int *end = &integrity_data[1];
    const unsigned int *hash = &integrity_data[2];

    unsigned int h = 5381;

    while (start < *end) {
        h += (h << 5);
        h ^= *(unsigned char*)start++;
    }

    if (h != *hash) {
        __builtin_trap();  // 더 작은 바이너리
    }
}

void binary_integrity_2() {
	const unsigned int *s = &integrity_data[3];
	unsigned long start = *s;
    const unsigned int *end = &integrity_data[4];
    const unsigned int *hash = &integrity_data[5];

    unsigned int h = 5381;

    while (start < *end) {
        h += (h << 5);
        h ^= *(unsigned char*)start++;
    }

    if (h != *hash) {
        __builtin_trap();  // 더 작은 바이너리
    }
}

void binary_integrity_3() {
	const unsigned int *s = &integrity_data[6];
	unsigned long start = *s;
    const unsigned int *end = &integrity_data[7];
    const unsigned int *hash = &integrity_data[8];

    unsigned int h = 5381;

    while (start < *end) {
        h += (h << 5);
        h ^= *(unsigned char*)start++;
    }

    if (h != *hash) {
        __builtin_trap();  // 더 작은 바이너리
    }
}