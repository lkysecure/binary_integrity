#ifndef CAT_AR_LLVM_PASS_CODEINTEGRITY_H
#define CAT_AR_LLVM_PASS_CODEINTEGRITY_H

#include "llvm/IR/Module.h"

#include "include/JsonParser.h"

using namespace std;
using namespace llvm;

namespace coontec {
    class IntegrityCheckCodeInsertion {
    public:
        IntegrityCheckCodeInsertion() = default;
        IntegrityCheckCodeInsertion(string integrityConfigJson);
        static bool removeIntegrityCodeFromModule(Module& M, vector<string> integrityLists);
        static bool InlineIntegrityCode(Module &M, vector<string> integrityLists);
        bool run(Module& M);
    private:
        CodeIntegrityParser CIP;
        string integrityConfigJson;
        map<string, string> integrityConfigs;
    };
}

#endif // CAT_AR_LLVM_PASS_CODEINTEGRITY_H
