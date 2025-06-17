#include "llvm/Pass.h"
#include "llvm/IR/Function.h"
#include "llvm/IR/Instruction.h"
#include "llvm/IR/IRBuilder.h"
#include "llvm/IR/Dominators.h"
#include "llvm/IR/InstIterator.h"
#include "llvm/IR/Verifier.h"

#include "llvm/Transforms/Utils/Cloning.h"
#include "llvm/Transforms/Utils/ValueMapper.h"
#include "llvm/Transforms/Utils/PromoteMemToReg.h"

#include "llvm/Analysis/AssumptionCache.h"
#include "llvm/Analysis/TargetLibraryInfo.h"
#include "llvm/Analysis/LoopInfo.h"

#include "include/RandomBinaryIntegrity.h"

#include <spdlog/spdlog.h>

#define DEBUG_TYPE "BinaryIntegrity"

namespace coontec {
    IntegrityCheckCodeInsertion::IntegrityCheckCodeInsertion(string integrityConfigJson) {
        this->integrityConfigJson = std::move(integrityConfigJson);

        CIP = CodeIntegrityParser(this->integrityConfigJson);

        this->integrityConfigs = CIP.getMapToIntegrityConfigs();

        assert(!this->integrityConfigs.empty() && "integrity Config Json Parsing Error");
    }

    bool IntegrityCheckCodeInsertion::removeIntegrityCodeFromModule(Module& M, vector<string> integrityLists) {
            Function* func;

            for(const auto& list : integrityLists) {
                func = M.getFunction(list);

                if(!func) {
                        errs() << list << " function not founded...";
                        return false;
                }

                func->replaceAllUsesWith(UndefValue::get(func->getType()));
                func->eraseFromParent();
            }

            return true;
    }

    bool IntegrityCheckCodeInsertion::InlineIntegrityCode(Module &M, vector<string> integrityLists) {
        bool changed = false;

        for(const auto& list : integrityLists) {
            Function *targetFunc = M.getFunction(list);
            if(!targetFunc || targetFunc->isDeclaration()) {
                return false;
            }

            // 1. collect code integrity function
            for(auto &F : M) {
                if(F.isDeclaration())
                    continue;

                SmallVector<CallBase*> callsToInline;

                for(Instruction &I : instructions(F)) {
                    if(auto *CI = dyn_cast<CallBase>(&I)) {
                        if(CI->getCalledFunction() == targetFunc) {
                            callsToInline.push_back(CI);
                        }
                    }
                }

                if(callsToInline.empty())
                    continue;
                else {
                    for(auto *CB : callsToInline) {
                        spdlog::info("---- Found inlining target function from {}", F.getName().str());
                    }
                }

                // 2. ready for analysis
                InlineFunctionInfo IFI;

                for(auto CI : callsToInline) {
                    auto result = InlineFunction(*CI, IFI);

                    if(result.isSuccess()) {
                        spdlog::info("------ inlining success");
                        changed = true;
                    } else {
                        spdlog::info("------ inlining failed");
                    }
                }

                SmallVector<AllocaInst *> allocas;
                BasicBlock &entryBB = F.getEntryBlock();

                for(auto &I : entryBB) {
                    if(auto *AI = dyn_cast<AllocaInst>(&I)) {
                        if(AI->isStaticAlloca()) {
                            allocas.push_back(AI);
                        }
                    }
                }

                if(!allocas.empty()) {
                    DominatorTree DT(F);
                    PromoteMemToReg(allocas, DT);
                }

                if(verifyFunction(F, &errs())) {
                    errs() << "Verification failed after inlining/promoting in function: " << F.getName() << "\n";
                    return false;
                }
            }
        }

        return true;
    }

    bool IntegrityCheckCodeInsertion::run(Module &M) {

        // 1. Insert integrity function
        for(auto &F : M) {
            StringRef FName = F.getName();
            for(const auto& [function, integrity] : this->integrityConfigs) {
                if(!FName.compare(function)) {
                    BasicBlock &BB = F.getEntryBlock();
                    IRBuilder<> IRB(&BB);

                    Function *func = M.getFunction(integrity);

                    if(!func || func->isDeclaration()) {
                        spdlog::error("binary_integrity function is not found");
                        return false;
                    }

                    IRB.SetInsertPoint(BB.getFirstNonPHI());
                    auto callInst = IRB.CreateCall(func);

                    if(!callInst) {
                        spdlog::error("call instruction create failed");
                        return false;
                    }
                }
            }          
        }

        // 2. collect integrity function info
        vector<string> integrityLists;
        for(const auto& [function, integrity] : this->integrityConfigs) {
            integrityLists.push_back(integrity);
        }

        // 3. inline integrity function
        if(!InlineIntegrityCode(M, integrityLists)) {
            errs() << "Inline binary_integrity function failed\n";
            return false;
        }
        

        // 4. remove integrity function
        if(!removeIntegrityCodeFromModule(M, integrityLists)) {
            errs() << "Remove binary_integrity Function from Module failed\n";
            return false;
        }

        return true;
    }
}

