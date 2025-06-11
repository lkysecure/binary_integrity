#ifndef CAT_AR_LLVM_PASS_JSONPARSER_H
#define CAT_AR_LLVM_PASS_JSONPARSER_H

#include <string>
#include <vector>
#include <map>

using namespace std;

namespace coontec {
    class CodeIntegrityParser {
    private:
        string integrityConfigFile;
        map<string, string> mapToIntegrityConfigs;
    public:
        CodeIntegrityParser()= default;
        CodeIntegrityParser(const string&  integrityConfigFile);
        string getIntegrityConfigFile();
        map<string, string> getMapToIntegrityConfigs();
    };
}

#endif //CAT_AR_LLVM_PASS_JSONPARSER_H
