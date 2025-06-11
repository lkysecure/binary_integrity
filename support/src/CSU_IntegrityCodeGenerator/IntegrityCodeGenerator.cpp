#include <iostream>
#include <fstream>

#include <spdlog/spdlog.h>

#include "support/include/CSU_IntegrityCodeGenerator/IntegrityCodeGenerator.h"

namespace coontec{

#define DEFINE_HASH_TABLE(N, S, E, H) \
"const unsigned int hash_table_"#N"[] __attribute__((section(\".rodata\"))) = {"#S","#E","#H"};\n"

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
    
    IntegrityCodeGenerator::IntegrityCodeGenerator(string dummyPath, string hexString) {
        stringstream buffer;
        ifstream dummy(dummyPath);
        
        if(!dummy.is_open())
            spdlog::error("Cannot open dummy template: {}", dummyPath);
            
        buffer << dummy.rdbuf();
        
        this->dummyTemplate = buffer.str();
        
        dummy.close();

        this->hexString = hexString;
    }

    string IntegrityCodeGenerator::createIntegrityCodeFile(string dirPath){
        string modifiedData = this->dummyTemplate;
        size_t pos = modifiedData.find("__binary_integrity");
        if (pos != string::npos) {
            modifiedData.replace(pos, 18, "__binary_integrity_" + this->hexString);
        }
        pos = modifiedData.find("0xDEADBEEF");
        
        if (pos != string::npos) {
            modifiedData.replace(pos, 10, "0x" + this->hexString);
        }

        string fileName = "/binary_integrity_" + this->hexString;
        string filePath = dirPath + fileName + ".c";
        
        ofstream oFile(filePath);
        if(oFile.is_open()){
            oFile << modifiedData;
            oFile.close();
            return filePath;
        } else {
            spdlog::error("File {} open failed", filePath);
            return "";
        }
    }
};
