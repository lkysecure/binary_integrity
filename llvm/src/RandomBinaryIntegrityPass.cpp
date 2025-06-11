#include "llvm/IR/PassManager.h"

#include "llvm/Support/raw_ostream.h"
#include "llvm/Support/CommandLine.h"
#include "llvm/Passes/PassPlugin.h"
#include "llvm/Passes/PassBuilder.h"

#include <iostream>
#include <string>

#include "include/RandomBinaryIntegrity.h"

using namespace std;
using namespace llvm;

#define DEBUG_TYPE "CodeIntegrity_Pass"

namespace coontec{
    class CodeIntegrityPass : public PassInfoMixin<CodeIntegrityPass> {
        public:
            static char ID;
            CodeIntegrityPass() {}
            CodeIntegrityPass(string integrityConfig)
                            : ClIntegrityConfig(move(integrityConfig)) {}
            PreservedAnalyses run(Module &M, ModuleAnalysisManager &AM);
            bool doInitialization(Module &M, ModuleAnalysisManager &AM);
        private:
          IntegrityCheckCodeInsertion BII;
          string ClSecurityJson;
          int ClAnalysisDepth;
          string ClIntegrityConfig;
          int ClIntegrityStage;
    };

    bool CodeIntegrityPass::doInitialization(Module &M, ModuleAnalysisManager &AM) {
#ifdef ALPS_DEBUG
        errs() << "[Start Process] Code Integrity Instrumentation Started..\n";
        errs() << "\t[Json File Path]: " << ClSecurityJson << "\n";
        errs() << "\t[Stage]: " << (ClIntegrityStage == 1 ? "Dummy Mode" : "Integrity Mode") << "\n";
        errs() << "\t[Config File Name]: " << ClIntegrityConfig << "\n";
        errs() << "\t[Analysis Depth]: " << (ClAnalysisDepth == 1 ? "Function Base" : "File Base") << "\n";
#endif

        BII = IntegrityCheckCodeInsertion(ClIntegrityConfig);

        return true;
    }

    PreservedAnalyses CodeIntegrityPass::run(Module &M, ModuleAnalysisManager &MAM) {
        this->doInitialization(M, MAM);
#ifdef ALPS_DEBUG
        errs() << "json Path : " << ClSecurityJson << "\n";
#endif
        BII.run(M);
        return PreservedAnalyses::none();
    }
}

llvm::PassPluginLibraryInfo getCodeIntegrityPluginInfo() {
    return {
        LLVM_PLUGIN_API_VERSION, "civ", LLVM_VERSION_STRING,
        [](PassBuilder &PB){
            PB.registerPipelineParsingCallback(
                [](StringRef Name, ModulePassManager &MPM,
                   ArrayRef<PassBuilder::PipelineElement>){
                    if (Name.startswith("civ")) {
                        StringRef ArgsStr = Name.substr(strlen("civ:"));

                        string ClIntegrityConfig;
                        int ClAnalysisDepth;
                        int ClIntegrityStage;

                        SmallVector<StringRef, 4> Args;
                        ArgsStr.split(Args, "|");
                        for(StringRef Arg : Args) {
                            auto [Key, Val] = Arg.split('=');
                            if (Key == "integrity_config") {
                                ClIntegrityConfig = Val.str();
                            }
                        }

                        MPM.addPass(coontec::CodeIntegrityPass(ClIntegrityConfig));
                        return true;
                    }
                    return false;
                }
            );
        }
    };
}

extern "C" LLVM_ATTRIBUTE_WEAK ::llvm::PassPluginLibraryInfo
llvmGetPassPluginInfo()
{
    return getCodeIntegrityPluginInfo();
}