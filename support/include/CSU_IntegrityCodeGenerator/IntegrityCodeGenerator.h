#ifndef INTEGRITY_CODE_GENERATOR_H
#define INTEGRITY_CODE_GENERATOR_H

#include <iostream>
#include <string>
#include <map>

#include <boost/unordered_map.hpp>

using namespace std;

namespace coontec {
    #define IDX_START_ADDR 0
    #define IDX_END_ADDR   1
    #define IDX_HASH       2

    class IntegrityCodeGenerator {
    private:
        // 무결성 검증 코드 파일 생성 경로
        string filePath;

        // Hash Table map
        // 구성 포멧: {${보호 대상 함수}: {${start_addr}, ${end_addr}, ${hash}}
        unordered_map<string, vector<string>> hashTable;
    public:
        IntegrityCodeGenerator(string filePath, 
                               unordered_map<string, vector<string>> hashTable)
                               : filePath(filePath), hashTable(hashTable) {}

        // 무결성 검증 코드 생성
        map<string, string> createIntegrityCodeFile();
    };
};

#endif //INTEGRITY_CODE_GENERATOR_H