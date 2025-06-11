#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <unistd.h>
#include <getopt.h>

#include <boost/json.hpp>
#include <utility>

#include <spdlog/spdlog.h>

#include "support/include/CSU_CodeBuilder/CodeBuilder.h"

using namespace coontec;

int main(int argc, char** argv) {
    // spdlog::set_level(spdlog::level::debug);

    spdlog::debug("=======================");
    spdlog::debug("start code builder test");
    spdlog::debug("=======================");

    string projectName;
    string workspace;
    string llvmPass;
    string dummyPath;
    string securityJson;
    string option;

    int opt;
    while ((opt = getopt(argc, argv, "p:w:l:d:s:n:")) != -1) {
        switch (opt) {
            case 'p':
                projectName = optarg;
                break;
            case 'w':
                workspace = optarg;
                break;
            case 'l':
                llvmPass = optarg;
                break;
            case 'd':
                dummyPath = optarg;
                break;
            case 's':
                securityJson = optarg;
                break;
            case 'n':
                option = optarg;
                break;
            default:
                spdlog::error("Invalid option: -{}", optopt);
                spdlog::error("Usage: {} -p <projectName> -w <workspace> -l <llvmPass> -d <dummyPath> -s <securityJson> -n <option>", argv[0]);
                return 1;
        }
    }

    spdlog::info("[PROJECT LOG] Project: {}", projectName);
    spdlog::info("[PROJECT LOG] Workspace: {}", workspace);
    spdlog::info("[PROJECT_LOG] LLVM Pass: {}", llvmPass);
    spdlog::info("[PROJECT LOG] Dummy Path: {}", dummyPath);
    spdlog::info("[PROJECT LOG] Security Json: {}", securityJson);
    spdlog::info("[PROJECT LOG] option: {}", option);

    CodeBuilder builder(projectName, workspace, llvmPass, dummyPath, securityJson, option);
    if(builder.doCodeIntegrity()){
        spdlog::info("[PROJECT LOG] Code Integrity Success");
    } else {
        spdlog::error("[PROJECT LOG] Code Integrity Failed");
    }

    return 0;
}
