#include <iostream>
#include <fstream>
#include <algorithm>
#include <random>
#include <ctime>
#include <set>

#include <boost/regex.hpp>

#include <spdlog/spdlog.h>
#include <spdlog/fmt/ranges.h>

#include "llvm/IRReader/IRReader.h"
#include "llvm/Support/raw_ostream.h"
#include "llvm/IR/LLVMContext.h"
#include "llvm/Passes/PassBuilder.h"
#include "llvm/Support/FileSystem.h"

#include "support/include/CSU_CodeBuilder/CodeBuilder.h"
#include "support/include/CSU_CodeBuilder/CmdLLVM.h"
#include "support/include/CSU_CodeBuilder/FunctionExtractor.h"
#include "support/include/CSU_HashGenerator/HashGenerator.h"
#include "support/include/CSU_IntegrityCodeGenerator/IntegrityCodeGenerator.h"

#include "CAT_AR_Configuration/include/ConfigParser.h"

namespace coontec {

    TargetConfig::TargetConfig(const string& input, const string& output) {
        this->baseName = filesystem::path(input).stem().string();

        this->input = filesystem::path(input);
        this->IR = (this->input.parent_path() / this->baseName).string() + IR_EXTENSION;
        this->BC = (this->input.parent_path() / this->baseName).string() + BC_EXTENSION;
        this->mergeBC = (this->input.parent_path() / this->baseName).string() + MERGE_BC_EXTENSION;
        this->mergeIR = (this->input.parent_path() / this->baseName).string() + MERGE_IR_EXTENSION;
        this->insertIR = (this->input.parent_path() / this->baseName).string() +  + INSERT_IR_EXTENSION;
        this->object = (this->input.parent_path() / this->baseName).string() + OBJECT_EXTENSION;
        this->output = output;

        spdlog::debug("==== Target Config Information ====");
        spdlog::debug("input: {}", this->input.string());
        spdlog::debug("IR: {}", this->IR.string());
        spdlog::debug("BC: {}", this->BC.string());
        spdlog::debug("mergeBC: {}", this->mergeBC.string());
        spdlog::debug("mergeIR: {}", this->mergeIR.string());
        spdlog::debug("insertIR: {}", this->insertIR.string());
        spdlog::debug("object: {}", this->object.string());
        spdlog::debug("===================================");
    }

    void TargetConfig::changeParentDir(filesystem::path parentDir) {
        this->IR = parentDir / this->IR.filename();
        this->BC = parentDir / this->BC.filename();
        this->mergeBC = parentDir / this->mergeBC.filename();
        this->mergeIR = parentDir / this->mergeIR.filename();
        this->insertIR = parentDir / this->insertIR.filename();

        spdlog::debug("==== Target Config Information ====");
        spdlog::debug("input: {}", this->input.string());
        spdlog::debug("changed IR: {}", this->IR.string());
        spdlog::debug("changed BC: {}", this->BC.string());
        spdlog::debug("changed mergeBC: {}", this->mergeBC.string());
        spdlog::debug("changed mergeIR: {}", this->mergeIR.string());
        spdlog::debug("changed insertIR: {}", this->insertIR.string());
        spdlog::debug("===================================");
    }

    string TargetConfig::getInput(){
        return this->input.string();
    }

    string TargetConfig::getIR(){
        return this->IR.string();
    }

    string TargetConfig::getBC(){
        return this->BC.string();
    }

    string TargetConfig::getMergeBC(){
        return this->mergeBC.string();
    }
    
    string TargetConfig::getMergeIR(){
        return this->mergeIR.string();
    }

    string TargetConfig::getInsertIR(){
        return this->insertIR.string();
    }

    string TargetConfig::getOutput(){
        return this->output.string();
    }

    bool WorkSpaceConfig::setWorkingDirectory(int directory) {
        this->currentWorkingDirectory = this->currentWorkspace / to_string(directory);

        // Try to create directory
        try{
            if(!filesystem::exists(this->currentWorkingDirectory)) {
                filesystem::create_directories(this->currentWorkingDirectory);
            } else {
                filesystem::remove_all(this->currentWorkingDirectory);
                filesystem::create_directories(this->currentWorkingDirectory);
            }
        } catch (filesystem::filesystem_error& e) {
            cerr << "Error: Creating Directory: " << this->currentWorkingDirectory << "\n";
            return false;
        }

        changeParentDir(this->currentWorkingDirectory);

        return true;
    }

    filesystem::path WorkSpaceConfig::getCurrentWorkingDirectory(){
        return this->currentWorkingDirectory;
    }

    filesystem::path WorkSpaceConfig::getWorkspace() {
        return this->currentWorkspace;
    }

    // map<string, map<string, int>> CodeBuilder::sortSymbolPriority(const map<string, map<string, vector<uint32_t>>>& hash_tables) {
    //     vector<pair<string, map<string, vector<uint32_t>>>> sorted_data(hash_tables.begin(), hash_tables.end());
    //     sort(sorted_data.begin(), sorted_data.end(), [](const auto& a, const auto& b) {
    //         // 예외 처리: "address"가 없는 경우에 대한 대비
    //         if (a.second.find("address") == a.second.end() || b.second.find("address") == b.second.end()) {
    //             return false; // 또는 true, 원하는 대로 조정
    //         }
    //         return a.second.at("address")[0] > b.second.at("address")[0];
    //     });

    //     // 결과 저장용 map
    //     map<string, map<string, int>> symbol_ranges;
    //     int current_start = 1;

    //     for (const auto& [symbol, info] : sorted_data) {
    //         int bbcount = 0;
    //         if (info.find("bbcount") != info.end() && !info.at("bbcount").empty()) {
    //             bbcount = info.at("bbcount")[0];
    //         }
    //         int start = current_start;
    //         int end = start + bbcount - 1;

    //         // map<string, int>에 값을 추가
    //         symbol_ranges[symbol] = {{"start", start}, {"end", end}};
    //         current_start = end + 1;
    //     }

    //     // 디버그 출력
    //     for (const auto& [symbol, range_values] : symbol_ranges) {
    //         spdlog::debug("Symbol: {}, Start: {}, End: {}", 
    //                         symbol , range_values.at("start") , range_values.at("end"));
    //     }

    //     return symbol_ranges;
    // }

    map<string, uint32_t> CodeBuilder::extractSymbolAddressMap(map<string, string> symbolsInfo){
        map<string, uint32_t> symbol_list;
        boost::regex pattern(R"(([0-9a-f]+) <(\w+)>:)");
        for(auto [symbol, output] : symbolsInfo){
            boost::sregex_iterator it(output.begin(), output.end(), pattern);
            boost::sregex_iterator end;

            while (it != end) {
                string address_str = (*it)[1];
                string name = (*it)[2];
                uint32_t address = stoull(address_str, nullptr, 16);
                symbol_list[symbol] = address;
                ++it;
            }
        }
        

        spdlog::debug("Symbol list: ");
        for (const auto& [symbol, address] : symbol_list) {
            spdlog::debug("ㄴ[symbol: {}, address: {}]", symbol, address);
        }

        return symbol_list;
    }

    bool CodeBuilder::doOptPass(boost::json::object configJson, vector<string>& insertedFiles, int mode, string options){
        // 원본 소스코드의 IR 코드 변환
        // this->llvm.createIr(this->workspace.getInputTarget(), this->workspace.getIRTarget());
        
        // 생성된 무결성 검증 코드 파일 리스트 수집 및 문자열 이어 붙이기
        string linked_files = " ";
        for(const auto& file : insertedFiles){
            // string bcTarget = filesystem::path(file).parent_path().string() + BC_EXTENSION;
            string bcTarget = filesystem::path(file).replace_extension().string() + BC_EXTENSION;
//            spdlog::debug("[doOptPass] bcTarget = {}", bcTarget);
            llvm.createBC(file, bcTarget);
            linked_files += bcTarget + " ";
        }

        linked_files += workspace.getInput();

        // 수집한 파일들의 llvm-link 수행
        llvm.link(linked_files, workspace.getMergeBC());
        
        // llvm-link로 생성된 BC 파일을 IR 파일로 변환
        llvm.llvmDis(workspace.getMergeBC(), workspace.getMergeIR());
        
        // opt 실행 (Dummy, Integrity mode)
        auto jsonToString = boost::json::serialize(configJson);
        spdlog::debug("{}", jsonToString);

        ofstream jsonFile((workspace.getCurrentWorkingDirectory() / "config.json").string());
        jsonFile << jsonToString;
        jsonFile.close();

        llvm.optPass(workspace.getCurrentWorkingDirectory()/"config.json",
                     workspace.getMergeIR(),
                     workspace.getInsertIR());

        // ELF 파일 생성
        llvm.createElf(workspace.getInsertIR(), workspace.getOutput(), options);

        return true;
    }

    WorkSpaceConfig& CodeBuilder::getWorkspaceConfig(){
        return workspace;
    }

    CodeBuilder::CodeBuilder(string projectName, 
                             string buildDirPath, 
                             string llvmPassPath, 
                             string dummyPath, 
                             string securityJson,
                             string option) {
        this->target = buildDirPath + "/llvm-ir/" + projectName + "_opt/" + projectName + ".bc";
        this->output = buildDirPath + "/llvm-ir/" + projectName + "_exe/" + projectName + "_exe";
        this->workspacePath = buildDirPath + "/llvm-ir/" + projectName + "_opt";
        this->compilerDirPath = "/usr/lib/llvm-13/bin";
        this->llvmPassPath = llvmPassPath;
        this->securityJson = securityJson;
        this->dummyPath = dummyPath;
        this->option = option;

        this->workspace = WorkSpaceConfig(this->target, this->output, this->workspacePath);
        this->llvm = LLVM(this->compilerDirPath, this->llvmPassPath);

        ConfigParser& configParser = ConfigParser::getInstance();
        ProjectConfig& projectConfig = configParser.getProjectConfig();
        projectConfig.setSecurityPath(this->securityJson);
        projectConfig.setValidated(true);
        ConfigParser::getInstance().parsingSecurity();
    }
    
    boost::json::object CodeBuilder::createIntegrityConfig(
                                                map<string, map<string, vector<uint32_t>>> symbolTable, 
                                                map<string, vector<string>> hashList)
    {
        boost::json::object integrityConfig;
        boost::json::array symbolArrayObj;
        for(auto [symbol, data] : symbolTable) {
            boost::json::object symbolObj;
            symbolObj["symbol"] = symbol;
            symbolObj["address"] = data["address"][0];
            symbolObj["bbcount"] = data["bbcount"][0];
            boost::json::array files;
            for(const auto& list : hashList[symbol]){
                files.emplace_back(list);
            }
            symbolObj["files"] = files;

            symbolArrayObj.push_back(symbolObj);
        }
        integrityConfig["targets"] = symbolArrayObj;

        return integrityConfig;
    }

    vector<string> CodeBuilder::getTargetFunctions(string json){
        vector<string> functions;
        SecurityConfig& security = ConfigParser::getInstance().getSecurity();
        BinaryIntegrityConfig& BIConfig = security.getBinaryIntegrity();

        auto selectMode = BIConfig.getSelectMode();
        auto mode = selectMode.getMode();

        auto getTargets = [&functions](const auto& userDefines) {
            for(const auto& userdefine : userDefines){
                for(const auto& file : userdefine.getFiles()){
                    for(const auto& function : file.getFunctions()){
                        functions.push_back(function);
                    }
                }
            }
        };

        if(mode == mdUser){
            getTargets(selectMode.getUserDefines());
        } else if(mode == mdAll){
            getTargets(selectMode.getProbability().getTargets());
        } else{
            throw invalid_argument("invalid Select Mode");
        }

        spdlog::debug("\ttarget functions: [{}]", fmt::join(functions, ", "));

        return functions;
    }

    map<string, string> CodeBuilder::doObjDump(vector<string> symbols, string output){
        auto objdumpOutput = llvm.getObjDump(symbols, output);
        return objdumpOutput;
    }

    vector<string> CodeBuilder::extractAllFunctions() {
        vector<string> functions;

        LLVMContext ctx;
        SMDiagnostic err;

        unique_ptr<Module> mod = parseIRFile(this->workspace.getInput(), err, ctx);
        if(!mod) {
            spdlog::error("Parsing IR file is failed ({})", this->workspace.getInput());
            return {};
        }

        FunctionExtractor FE;
        if(!FE.run(*mod)){
            spdlog::error("The function lists are empty");
            return {};
        }

        functions = FE.getDefinedFunctions();

        spdlog::debug("functions: [{}]", fmt::join(functions, ", "));

        return functions;
    }

    unordered_map<string, string> CodeBuilder::createIntegrityVerificationMap(vector<string> targets, 
                                                                              vector<string> allFunctions) {
        random_device rd;
        mt19937 rng(rd());

        // 보호 대상 함수 리스트 무작위 섞기
        vector<string> shuffledTargets = targets;
        std::shuffle(shuffledTargets.begin(), shuffledTargets.end(), rng);

        // 전체 함수 중 보호 대상 개수만큼 호출자 선택
        vector<string> selectedCallers;
        std::sample(allFunctions.begin(), allFunctions.end(),
                    back_inserter(selectedCallers), targets.size(), rng);

        unordered_map<string, string> verificationMap;
        set<string> usedTargets;

        for(const auto& caller : selectedCallers) {
            bool assigned = false;
            for(const auto& target : shuffledTargets) {
                if(caller != target && usedTargets.count(target) == 0) {
                    verificationMap[caller] = target;
                    usedTargets.insert(target);
                    assigned = true;
                    break;
                }
            }

            if(!assigned) {
                spdlog::warn("Could not assign target for caller {}", caller);
            }
        }

        for(const auto& [caller, target] : verificationMap) {
            spdlog::debug("Verification Map: {}: {}", caller, target);
        }

        return verificationMap;
    }

#ifdef ARCH_X86
    bool CodeBuilder::doCodeIntegrity()
    {
        // 1. security json 파일로부터 보호 대상 함수 정보 추출
        spdlog::info("-- Extract target functions from security json...");
        vector<string> targetFunctionLists = getTargetFunctions(securityJson);

        // 2. 원본 IR 파일로부터 모든 함수 정보 추출
        spdlog::info("-- Extract all functions from target IR file...");
        vector<string> functionLists = extractAllFunctions();
        if(functionLists.empty()) {
            return false;
        }

        // 3. [모든 함수 정보], [보호 대상 함수 정보]를 입력으로 무결성 검증 랜덤화 규칙 선정
        // 3.1. 랜덤화 규칙 정보를 json format 파일로 생성
        spdlog::info("-- Create random verification mapping table...");
        auto mappingTable = createIntegrityVerificationMap(targetFunctionLists, functionLists);
        if(mappingTable.empty()) {
            return false;
        }

        // 4. Dummy 버전 무결성 검증 코드 삽입
        // 4.1. 보호 대상 함수의 개수 만큼 무결성 검증 코드 파일 생성
        unordered_map<string, vector<string>> hashTable;
        for(const auto& target : mappingTable) {
            hashTable[target.first] = {"0xDEADBEEF", "0xDEADBEEF", "0xDEADBEEF"};
        }
        IntegrityCodeGenerator codeGenerator(this->dummyPath, hashTable);
        if(codeGenerator.createIntegrityCodeFile().empty()){
            return false;
        }

        // 4.2. [랜덤화 규칙 정보 파일]과 [무결성 검증 코드 파일]을 기반으로 1차 무결성 검증 코드 삽입 수행
        // boost::json::object rootConfigJson;
        // boost::json::array symbolsArray;
        // int i = 0;
        // for(auto [target, table] : hashTable){
        //     boost::json::object symbolObj;
        //     symbolObj["function"] = target;
        //     symbolObj["integrity"] = "binary_integrity_" + to_string(i++);

        //     symbolsArray.push_back(symbolObj);
        // }
        // rootConfigJson["targets"] = symbolsArray;
        // doOptPass(rootConfigJson, insertedFiles, DUMMY_MODE, this->option);

        // 4.3. 1차 무결성 검증 코드 삽입으로 생성된 IR 파일을 기반으로 실행 파일 생성

        // 5. Dummy 버전 실행 파일을 대상으로 보호 대상별 Hash 값 산출

        // 6. Final 버전 무결성 검증 코드 삽입
        // 6.1. 보호 대상 함수의 개수 만큼 무결성 검증 코드 파일 생성

        // 6.2. [랜덤화 규칙 정보 파일]과 [무결성 검증 코드 파일]을 기반으로 1차 무결성 검증 코드 삽입 수행

        // 6.3. 1차 무결성 검증 코드 삽입으로 생성된 IR 파일을 기반으로 실행 파일 생성

        return true;

        // auto symbolObjDump = doObjDump(targetSymbols, output);

        // // 현재 workspace를 "0" 번으로 설정하여 0/ 디렉터리 생성
        // getWorkspaceConfig().setWorkingDirectory(0);

        // // dummy mode로 opt pass 및 실행 파일 생성
        // auto symbolTables = extractSymbolAddressMap(symbolObjDump);

        // vector<string> insertedFiles;
        // insertedFiles.push_back(dummyPath);

        // boost::json::object rootConfigJson;
        // boost::json::array symbolsArray;
        // for(auto [symbol, address] : symbolTables){
        //     boost::json::object symbolObj;
        //     symbolObj["symbol"] = symbol;
        //     symbolObj["address"] = address;
        //     symbolObj["bbcount"] = 0;
        //     symbolObj["files"] = boost::json::array();

        //     symbolsArray.push_back(symbolObj);
        // }
        // rootConfigJson["targets"] = symbolsArray;
        // doOptPass(rootConfigJson, insertedFiles, DUMMY_MODE, this->option);

        // auto objdumpOutput = doObjDump(targetSymbols, getWorkspaceConfig().getOutput());

        // HashCalculator calculator(targetSymbols, objdumpOutput);
        // auto hashTables = calculator.getHashTables();

        // for(auto& symbol : targetSymbols){
        //     hashTables[symbol]["address"].push_back(symbolTables[symbol]);
        // }

        // int totalBbcount = 0;
        // for(auto& [symbol, data] : hashTables){
        //     totalBbcount += data.at("bbcount")[0];
        // }

        // for(auto [symbol, data] : hashTables){
        //     spdlog::debug("symbol: {}", symbol);
        //     spdlog::debug("ㄴ address: {}", data["address"][0]);
        //     spdlog::debug("ㄴ bbcount: {}", data["bbcount"][0]);
        // }

        // auto symbolRange = sortSymbolPriority(hashTables);

        // vector<string> codeFileList;
        // map<string, vector<string>> hashLists;
        // bool isDummyStage = true;
        // map<string, map<string, vector<uint32_t>>> integrityHashTables;

        // for(int i = 1; i <= totalBbcount; ++i){
        //     string currentSymbol;
        //     spdlog::info("===================================");
        //     spdlog::info("stage {} proceed..", i);
        //     for (const auto& [symbol, rangeValue] : symbolRange) {
        //         if (rangeValue.at("start") <= i && i <= rangeValue.at("end")) {
        //             currentSymbol = symbol;
        //         }
        //     }
        //     spdlog::info("current stage symbol: {}", currentSymbol);
        //     spdlog::info("===================================");

        //     auto currentHashTables = isDummyStage ? hashTables : integrityHashTables;
        //     if(isDummyStage) isDummyStage = false;

        //     getWorkspaceConfig().setWorkingDirectory(i);
        //     string configFilePath = (getWorkspaceConfig().getCurrentWorkingDirectory() / "config.json").string();
        //     spdlog::info("configFilePath: {}", configFilePath);

        //     int hashIndex = 0;
        //     for (const auto& [symbol, rangeValue] : symbolRange) {
        //         if (rangeValue.at("start") <= i && i <= rangeValue.at("end")) {
        //             hashIndex = rangeValue.at("end") - i;
        //         }
        //     }

        //     // Create binary integrity code in string version
        //     int hashValue = currentHashTables[currentSymbol]["hash_table"][hashIndex];
        //     std::stringstream ss;
        //     ss << hex << uppercase << hashValue;

        //     IntegrityCodeGenerator icg(dummyPath, ss.str());
        //     auto filePath = icg.createIntegrityCodeFile(getWorkspaceConfig().getCurrentWorkingDirectory().string());

        //     // Insert integrity code list into hash list
        //     hashLists[currentSymbol].insert(hashLists[currentSymbol].begin(), "__binary_integrity_" + ss.str());
        //     ofstream list_file(configFilePath);
        //     for (const auto& data : codeFileList) {
        //         list_file << data << "\n";
        //     }
        //     list_file.close();

        //     insertedFiles.push_back(filePath);
        //     if (i == totalBbcount) {
        //         insertedFiles.erase(insertedFiles.begin());
        //     }

        //     auto integrityConfig = createIntegrityConfig(hashTables, hashLists);

        //     doOptPass(integrityConfig, insertedFiles, INTEGRITY_MODE, this->option);

        //     objdumpOutput = doObjDump(targetSymbols, getWorkspaceConfig().getOutput());
        //     calculator = HashCalculator(targetSymbols, objdumpOutput);
        //     integrityHashTables = calculator.getHashTables();
        // }

        // return true;
    }
#endif

#ifdef ARCH_ARM32
    bool CodeBuilder::doCodeIntegrity() {
        vector<string> targetSymbols = getTargetFunctions(securityJson);

        auto objdumpOutput = doObjDump(targetSymbols, output);

        // 현재 workspace를 "0" 번으로 설정하여 0/ 디렉터리 생성
        getWorkspaceConfig().setWorkingDirectory(0);

        // dummy mode로 opt pass 및 실행 파일 생성
        auto symbolTables = extractSymbolAddressMap(objdumpOutput);

        boost::json::object rootConfigJson;
        boost::json::array symbolsArray;
        for(auto [symbol, address] : symbolTables){
            boost::json::object symbolObj;
            symbolObj["symbol"] = symbol;
            symbolObj["address"] = address;
            symbolObj["bbcount"] = 0;
            symbolObj["files"] = boost::json::array();

            symbolsArray.push_back(symbolObj);
        }
        rootConfigJson["targets"] = symbolsArray;

        vector<string> insertedFiles;
        insertedFiles.push_back(dummyPath);
        doOptPass(rootConfigJson, insertedFiles, DUMMY_MODE, "");

        objdumpOutput = doObjDump(targetSymbols, getWorkspaceConfig().getOutput());

        HashCalculator calculator(targetSymbols, objdumpOutput);
        auto hashTables = calculator.getHashTables();

        for(auto& symbol : targetSymbols){
            hashTables[symbol]["address"].push_back(symbolTables[symbol]);
        }

        int totalBbcount = 0;
        for(auto& [symbol, data] : hashTables){
            totalBbcount += data.at("bbcount")[0];
        }

        for(auto [symbol, data] : hashTables){
            spdlog::debug("symbol: {}", symbol);
            spdlog::debug("ㄴ address: {}", data["address"][0]);
            spdlog::debug("ㄴ bbcount: {}", data["bbcount"][0]);
        }

        auto symbolRange = sortSymbolPriority(hashTables);

        vector<string> codeFileList;
        map<string, vector<string>> hashLists;
        map<string, vector<string>> fileLists;
        bool isDummyStage = true;
        map<string, map<string, vector<uint32_t>>> integrityHashTables;

        // dummy.c 라는 템플릿 파일을 문자열 형태로 읽기
        ifstream dummyFile(dummyPath);
        stringstream buffer;
        buffer << dummyFile.rdbuf();
        string dummyTemplate = buffer.str();
        dummyFile.close();

        for(auto& [symbol, info] : hashTables){
            for(auto& hash : info["hash_table"]){
                stringstream ss;
                ss << hex << uppercase << hash;

                IntegrityCodeGenerator icg(dummyPath, ss.str());
                auto filePath = icg.createIntegrityCodeFile(getWorkspaceConfig().getCurrentWorkingDirectory().string());
                
                // Dummy가 삽입된 실행 파일의 Hash 값 저장
                if(filePath != ""){
                    fileLists[symbol].push_back(filePath);
                    hashLists[symbol].push_back("__binary_integrity_" + ss.str());
                }
                else
                    return false;
            }
        }

        auto integrityConfig = createIntegrityConfig(hashTables, hashLists);

        insertedFiles.clear();
        for(auto [symbol, files] : fileLists){
            for(const auto& file : files){
                insertedFiles.push_back(file);
            }
        }
        doOptPass(integrityConfig, insertedFiles, INTEGRITY_MODE, "");

        for(int i = 1; i <= totalBbcount; ++i){
            string currentSymbol;
            spdlog::info("===================================");
            spdlog::info("stage {} proceed..", i);
            for (const auto& [symbol, rangeValue] : symbolRange) {
                if (rangeValue.at("start") <= i && i <= rangeValue.at("end")) {
                    currentSymbol = symbol;
                }
            }
            spdlog::info("current stage symbol: {}", currentSymbol);
            spdlog::info("===================================");

            objdumpOutput = doObjDump(targetSymbols, getWorkspaceConfig().getOutput());
            calculator = HashCalculator(targetSymbols, objdumpOutput);
            integrityHashTables = calculator.getHashTables();

            getWorkspaceConfig().setWorkingDirectory(i);

            auto currentHashTables = integrityHashTables;
            int hashIndex = 0;
            for (const auto& [symbol, rangeValue] : symbolRange) {
                if (rangeValue.at("start") <= i && i <= rangeValue.at("end")) {
                    hashIndex = rangeValue.at("end") - i;
                }
            }
            spdlog::debug("{} symbol [{}] index is targeted", currentSymbol, hashIndex);

            // Create binary integrity code in string version
            int hashValue = currentHashTables[currentSymbol]["hash_table"][hashIndex];
            std::stringstream ss;
            ss << hex << uppercase << hashValue;

            // create integrity code text
            string codeText = createIntegrityCodeText(dummyTemplate, ss.str());

            // create integrity file
            auto filePath = createIntegrityCodeFile(
                                                    ss.str(), 
                                                    getWorkspaceConfig().getCurrentWorkingDirectory().string(), 
                                                    codeText);

            // Insert integrity code list into hash list
            if(filePath != ""){                
                hashLists[currentSymbol][hashIndex] = "__binary_integrity_" + ss.str();
                fileLists[currentSymbol][hashIndex] = filePath;
            }

            auto integrityConfig = createIntegrityConfig(hashTables, hashLists);

            vector<string> insertedFiles;
            for(auto [symbol, files] : fileLists){
                for(const auto& file : files){
                    insertedFiles.push_back(file);
                }
            }

            doOptPass(integrityConfig, insertedFiles, INTEGRITY_MODE, "");
        }
        return true;
    }
#endif
};