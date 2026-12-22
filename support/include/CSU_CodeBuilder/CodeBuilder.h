#ifndef CSC_CODEINTEGRITY_CODE_BUILDER_H
#define CSC_CODEINTEGRITY_CODE_BUILDER_H

#include <string>
#include <map>
#include <iostream>
#include <filesystem>

#include <boost/json.hpp>
#include <boost/unordered_map.hpp>

#include "support/include/CSU_CodeBuilder/CmdLLVM.h"

using namespace std;

namespace coontec {

    #define DUMMY_MODE 1
    #define INTEGRITY_MODE 2

    #define IR_EXTENSION ".ll"
    #define BC_EXTENSION ".bc"
    #define MERGE_BC_EXTENSION "_merge.bc"
    #define MERGE_IR_EXTENSION "_merge.ll"
    #define INSERT_BC_EXTENSION "_insert.bc"
    #define INSERT_IR_EXTENSION "_insert.ll"
    #define OBJECT_EXTENSION ".o"

    #define FIRST_BUILD_DIR "1st_build"

    class TargetConfig {
    private:
        string baseName;

        filesystem::path input;     // Target 원본 소스코드 (*.c or *.cpp or *.bc)
        filesystem::path IR;        // Target IR 파일 (*.ll)
        filesystem::path BC;        // Target BC 파일 (*.bc)
        filesystem::path output;    // Target의 실행 파일

        filesystem::path mergeBC;   // llvm-link 실행 후 생성된 BC 파일 (*_merge.bc)
        filesystem::path mergeIR;   // llvm-dis 실행 후 생성된 IR 파일 (*_merge.ll)
        filesystem::path insertIR;  // opt 실행 후 생성된 IR 파일 (*_insert.ll)
        filesystem::path object;    // Target Object 파일 (*.o)
    public:
        TargetConfig(){}
        TargetConfig(const string& input, const string& output);
        void changeParentDir(filesystem::path parentDir);
        string getInput();
        string getIR();
        string getBC();
        string getMergeBC();
        string getMergeIR();
        string getInsertIR();
        string getOutput();
    };

    class WorkSpaceConfig : public TargetConfig {
    private:
        filesystem::path currentWorkingDirectory;
        filesystem::path currentWorkspace;
    public:
        WorkSpaceConfig()= default;
        WorkSpaceConfig(string intput, string output, string& workspace)
            : TargetConfig(intput, output), currentWorkspace(workspace), currentWorkingDirectory(workspace) {}
        bool setWorkingDirectory(int directory);
        filesystem::path getCurrentWorkingDirectory();
        filesystem::path getWorkspace();
    };

    class CodeBuilder {
    private:
        LLVM llvm;
        WorkSpaceConfig workspace;

        string target;
        string output;
        string workspacePath;
        string compilerDirPath;
        string llvmPassPath;
        string securityJson;
        string dummyPath;
        string option;
    public:
        CodeBuilder(string projectName, 
                    string buildDirPath, 
                    string llvmPassPath, 
                    string dummyPath, 
                    string securityJson,
                    string option);

        // 심볼 우선순위 정렬
        map<string, map<string, int>> sortSymbolPriority(const map<string, map<string, vector<uint32_t>>>& hashTables);

        // 심볼 주소 추출
        map<string, uint32_t> extractSymbolAddressMap(map<string, string> symbolsInfo);

        // 코드 최적화 수행
        bool doInstrumentation(boost::json::array configJson, string filePath);

        // 1차(Dummy) 빌드 산출물을 별도 디렉토리에 보존
        void preserveFirstBuild();

        // 작업 디렉토리 설정
        WorkSpaceConfig& getWorkspaceConfig();

        // 무결성 config 파일 생성
        boost::json::object createIntegrityConfig(map<string, map<string, vector<uint32_t>>> symbolTable, 
                                map<string, vector<string>> hashList);

        // 심볼 정보 추출
        vector<string> getTargetFunctions(string json);
        map<string, string> doObjDump(vector<string> symbols, string output);

        vector<string> extractAllFunctions();
        unordered_map<string, string> createIntegrityVerificationMap(vector<string> targets, vector<string> allFunctions);

        // 무결성 코드 생성
        bool doCodeIntegrity();
    };
};

#endif //CSC_CODEINTEGRITY_CODE_BUILDER_H