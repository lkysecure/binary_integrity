#ifndef CSC_CODEINTEGRITY_FUNCTION_EXTRACTOR_H
#define CSC_CODEINTEGRITY_FUNCTION_EXTRACTOR_H

#include "llvm/IR/Module.h"

#include <string>
#include <vector>

using namespace std;
using namespace llvm;

namespace coontec {
    class FunctionExtractor {
    public:
        FunctionExtractor() {}
        bool run(Module& M);
        vector<string> getDefinedFunctions();
    private:
        vector<string> definedFunctions;
    };
}

#endif // CSC_CODEINTEGRITY_FUNCTION_EXTRACTOR_H
