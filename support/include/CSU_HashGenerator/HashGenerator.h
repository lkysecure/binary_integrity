#ifndef CSC_CODEINTEGRITY_HASH_GENERATOR_H
#define CSC_CODEINTEGRITY_HASH_GENERATOR_H

#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <boost/regex.hpp>
#include <boost/algorithm/string.hpp>
#include <boost/algorithm/hex.hpp>
#include <sstream>

using namespace std;

namespace coontec {
    struct ObjdumpInfo {
        string address;
        string hex;
        string disassemble;
        string comment;  
    };

    class HashCalculator {
    private:
        vector<string> targets;
        map<string, string> objdumpOutputs;
        uint32_t djb2(vector<string>& target);
        string formatToHex(long long value);
    public:
        HashCalculator(const vector<string>& targets, const map<string, string>& objdumpOutputs)
                : targets(targets), objdumpOutputs(objdumpOutputs) {}
        map<string, map<string, vector<uint32_t>>> getHashTables();
    };
}

#endif //CSC_CODEINTEGRITY_HASH_GENERATOR_H