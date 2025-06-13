#include "llvm/IR/Function.h"

#include "support/include/CSU_CodeBuilder/FunctionExtractor.h"

namespace coontec {
    bool FunctionExtractor::run(Module& M) {
        bool isEmpty = false;
        for(auto& F : M){
            if(!F.isDeclaration()){
                this->definedFunctions.push_back(F.getName().str());
                isEmpty = true;
            }
        }

        return isEmpty;
    }

    vector<string> FunctionExtractor::getDefinedFunctions() {
        return this->definedFunctions;
    }
}

