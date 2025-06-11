#ifndef INTEGRITY_CODE_GENERATOR_H
#define INTEGRITY_CODE_GENERATOR_H

#include <iostream>
#include <string>
#include <map>

#include <boost/unordered_map.hpp>

using namespace std;

namespace coontec {
    class IntegrityCodeGenerator {
    private:
        string dummyTemplate;
        string hexString;
    public:
        IntegrityCodeGenerator(string dummyPath, string hexString);

        // 무결성 검증 코드 생성
        string createIntegrityCodeFile(string dirPath);
    };
};

#endif //INTEGRITY_CODE_GENERATOR_H