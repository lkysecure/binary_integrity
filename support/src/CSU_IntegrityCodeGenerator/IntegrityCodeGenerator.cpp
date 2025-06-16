#include <iostream>
#include <fstream>

#include <spdlog/spdlog.h>

#include "support/include/CSU_IntegrityCodeGenerator/IntegrityCodeGenerator.h"

namespace coontec{

string include_string = "#include <stdio.h>\n";

string hash_table_template = \
"const unsigned int hash_table_{}[] __attribute__((section(\".rodata\"))) = {{{},{},{}}};\n";

string integrity_function_template = \
"void binary_integrity_{}() {{\n\
    const unsigned int* s   = &hash_table_{}[0];\n\
    unsigned long start     = *s;\n\
    const unsigned int* end = &hash_table_{}[1];\n\
    const unsigned int* hash= &hash_table_{}[2];\n\
    \n\
    unsigned int h = 5381;\n\
    printf(\"s: 0x%08X, e: 0x%08X\", *s, *end);\n\
    while (start < *end) {{\n\
        printf(\"%02X \", *(unsigned char*)start);\n\
        h += (h << 5);\n\
        h ^= *(unsigned char*)start++;\n\
    }}\n\
    \n\
    printf(\"hash: 0x%08X\\n\", h);\n\
    if (h != *hash) {{\n\
        __builtin_trap();\n\
    }}\n\
}}\n";
    
    map<string, string> IntegrityCodeGenerator::createIntegrityCodeFile(){
        map<string, string> integrityConfig;
        string text;

        text.append(include_string);

        // Hash Table 생성
        int idx = 0;
        for(const auto& [caller, table] : this->hashTable) {
            text.append(fmt::format(hash_table_template, to_string(idx++), table[IDX_START_ADDR], 
                                                                           table[IDX_END_ADDR], 
                                                                           table[IDX_HASH]));
        }

        idx = 0;
        for(const auto& [caller, table] : this->hashTable) {
            text.append(fmt::format(integrity_function_template, to_string(idx), to_string(idx), to_string(idx), to_string(idx)));
            integrityConfig[caller] = "binary_integrity_" + to_string(idx++);
        }
        
        ofstream integrityFile(this->filePath);
        if(integrityFile.is_open()){
            integrityFile << text;
            integrityFile.close();
            return integrityConfig;
        } else {
            spdlog::error("File {} open failed", this->filePath);
            return {};
        }
    }
};
