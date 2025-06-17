#include "include/JsonParser.h"

#include <boost/json.hpp>
#include <spdlog/spdlog.h>

#include <fstream>
#include <map>
#include <iostream>

#define DEBUG_TYPE "CodeIntegrity_Parser"

namespace coontec {
    CodeIntegrityParser::CodeIntegrityParser(const string& integrityConfigFile) {
        this->integrityConfigFile = integrityConfigFile;

        ifstream jsonIfstream(this->integrityConfigFile, ios::in | ios::binary);

        if(!jsonIfstream) {
            throw runtime_error("Cannot open file : " + this->integrityConfigFile);
        }

        string integrityConfigStr = string(istreambuf_iterator<char>(jsonIfstream), 
                                           istreambuf_iterator<char>());
        
        boost::json::array rootArray = boost::json::parse(integrityConfigStr).as_array();                                            

        for(auto &target : rootArray) {
            boost::json::object targetObj = target.as_object();
            string caller = targetObj.at("caller").as_string().c_str();
            string function = targetObj.at("function").as_string().c_str();
            this->mapToIntegrityConfigs[caller] = function;
        }

// #ifdef ALPS_DEBUG
        for(const auto& [caller, function] : this->mapToIntegrityConfigs) {
            spdlog::info("---- Caller: {}, Function: {}", caller, function);
        }
// #endif
    }

    string CodeIntegrityParser::getIntegrityConfigFile() {
        return this->integrityConfigFile;
    }

    map<string, string> CodeIntegrityParser::getMapToIntegrityConfigs() {
        return this->mapToIntegrityConfigs;
    }

}


