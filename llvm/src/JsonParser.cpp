#include "include/JsonParser.h"

#include <boost/json.hpp>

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
            string function = targetObj.at("function").as_string().c_str();
            string integrity = targetObj.at("integrity").as_string().c_str();
            this->mapToIntegrityConfigs[function] = integrity;
        }

// #ifdef ALPS_DEBUG
        for(const auto& [function, integrity] : this->mapToIntegrityConfigs) {
            cout << "Function: " << function << ", Integrity: " << integrity << endl;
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


