#ifndef CSC_CODEINTEGRITY_CMD_LLVM_H
#define CSC_CODEINTEGRITY_CMD_LLVM_H

#include <string>
#include <map>
#include <vector>

using namespace std;

namespace coontec {   
    class LLVM {
    private:
        string compilerPath;
        string llvmPass;

        string cmdClang;
        string cmdLLVMLink;
        string cmdOpt;
        string cmdLLVMDis;
        string cmdLLVMObjdump;

        string crossCompileOption;

        string execCmd(const string& cmd) const;

    public:
        LLVM(){}
        LLVM(const string& compilerPath, const string& llvmPass);

        void doCmd(const string& cmd) const;
        void createObj(const string& inFile) const;
        void createIR(const string& inFile, const string& outFile) const;
        void createBC(const string& inFile, const string& outFile) const;
        void createElf(const string& inFile, const string& outFile, const string& options) const;
        void llvmLink(const string& inFiles, const string& outFile) const;
        void llvmOpt(const string& integrityConfigJson, 
                     const string& inIr, 
                     const string& outIr) const;
        void llvmDis(const string& inFile, const string& outfile) const;
        [[nodiscard]] map<string, string> getObjDump(const vector<string>& targets, const string& outFile) const;
    };
};

#endif //CSC_CODEINTEGRITY_CMD_LLVM_H