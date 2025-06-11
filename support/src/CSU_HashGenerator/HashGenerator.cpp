#include <iostream>
#include <sstream>
#include <string>

#include <boost/regex.hpp>
#include <boost/algorithm/string.hpp>

#include <spdlog/spdlog.h>

#include "support/include/CSU_HashGenerator/HashGenerator.h"

#define HASH_TABLE
#define INTEGRITY_CODE(name, idx)

namespace coontec{
    uint32_t HashCalculator::djb2(vector<string>& target) {
        uint32_t hash = 5381;
        for (const string& x : target) {
            auto byteVal = static_cast<uint32_t>(stoul(x, nullptr, 16));
            hash = ((hash << 5) + hash) ^ byteVal;
        }
        return hash;
    }

    string HashCalculator::formatToHex(long long value) {
        stringstream ss;
        ss << hex << value;
        return ss.str();
    }

#ifdef ARCH_X86
    map<string, map<string, vector<uint32_t>>> HashCalculator::getHashTables() {
        map<string, map<string, vector<uint32_t>>> hashTables;

        for (const string& target : this->targets) {
            spdlog::info("==============================");
            spdlog::info("Generate \"{}\" Hash Table...", target);
            spdlog::info("==============================");

            map<string, vector<uint32_t>> targetTable;
            vector<string> addrTable;
            vector<vector<string>> hexTable;
            vector<string> immTable;
            vector<vector<string>> bbRange;
            vector<uint32_t> hashTable;
            int bb_count = 0;

            string data = objdumpOutputs.at(target);
            boost::regex re_data("[0-9a-f]{16} <");
            vector<string> data_split(boost::sregex_token_iterator(data.begin(), data.end(), re_data, -1), boost::sregex_token_iterator());

            for (const string& x : data_split) {
                boost::smatch match;
                boost::regex re_title(".*>:");
                string title;
                if (boost::regex_search(x, match, re_title)) {
                    title = match.str(0);
                } else {
                    title = "";
                }

                string symbolName = title.substr(0, title.size() - 2);
                if (symbolName != target) {
                    continue;
                } else {
                    vector<string> disassembleData;
                    boost::split(disassembleData, x, boost::is_any_of("\n"));

                    for (size_t i = 1; i < disassembleData.size(); ++i) {
                        string line = disassembleData[i];
                        if (line.find(':') != string::npos) {
                            string address = boost::trim_copy(line.substr(0, line.find(':')));
                            addrTable.push_back(address);

                            boost::regex reHex(":[0-9a-f ]+\t");
                            string hexdata;
                            boost::regex_search(line, match, reHex);
                            hexdata = match.str(0);
                            vector<std::string> hexVec;
                            boost::regex re_byte("[0-9a-f]{2}");
                            string::const_iterator search_start(hexdata.cbegin());
                            while (boost::regex_search(search_start, hexdata.cend(), match, re_byte)) {
                                hexVec.push_back(match.str());
                                search_start = match.suffix().first;
                            }
                            hexTable.push_back(hexVec);

                            string immdata;
                            size_t immPos = line.find("# imm = 0x");
                            if (immPos != string::npos) {
                                immdata = line.substr(immPos + 10);
                            } else {
                                immdata = "";
                            }
                            immTable.push_back(immdata);
                        } else {
                            spdlog::debug("Undefined Line: {}", line);
                        }
                    }
                }
            }

            addrTable.pop_back();
            hexTable.pop_back();
            immTable.pop_back();

            string addrLog;
            for (const auto& addr : addrTable) {
                if(addr.empty())
                    addrLog.append("\"\" ");
                addrLog.append(addr).append(" ");
            }
            spdlog::debug("address table: {}", addrLog);

            string hexLog;
            for (const auto& hexRow : hexTable) {
                for (const auto& hexVal : hexRow) {
                    if(hexVal.empty())
                        hexLog.append("\"\" ");
                    hexLog.append(hexVal).append(" ");
                }
            }
            spdlog::debug("hex data table: {}", hexLog);

            string immLog;
            for (const auto& imm : immTable) {
                if(imm.empty())
                    immLog.append("\"\" ");
                immLog.append(imm).append(" ");
            }
            spdlog::debug("immediate table: {}", immLog);

            long long startAddr = stoll(addrTable.front(), nullptr, 16);
            long long endAddr = stoll(addrTable.back(), nullptr, 16);
            for (size_t index = 0; index < immTable.size(); ++index) {
                if (!immTable[index].empty()) {
                    long long int_addr = stoll(immTable[index], nullptr, 16);
                    if ((startAddr < int_addr) && (int_addr < endAddr)) {
                        if (index + 1 < immTable.size() && index + 2 < immTable.size() &&
                            !immTable[index + 1].empty() && !immTable[index + 2].empty()) {
                            long long intNextAddr = stoll(immTable[index + 1], nullptr, 16);
                            long long intNextNextAddr = stoll(immTable[index + 2], nullptr, 16);
                            if (startAddr < intNextAddr && intNextAddr < endAddr && startAddr < intNextNextAddr && intNextNextAddr < endAddr) {
                                bbRange.push_back({formatToHex(intNextAddr), formatToHex(intNextNextAddr)});
                                bb_count++;
                            }
                        }
                    }
                }
            }

            string bbRangeLog;
            for (const auto& range : bbRange) {
                bbRangeLog.append("[").append(range[0]).append(", ").append(range[1]).append("] ");
            }
            spdlog::debug("BasicBlock Range: {}", bbRangeLog);

            for (const auto& range : bbRange) {
                long long startRange = stoll(range[0], nullptr, 16);
                long long endRange = stoll(range[1], nullptr, 16);
                vector<string> byte_list;
                for (const auto& address : addrTable) {
                    long long intRange = stoll(address, nullptr, 16);
                    if (startRange <= intRange && intRange < endRange) {
                        size_t index = &address - &addrTable[0];
                        for (const auto& item : hexTable[index]) {
                            byte_list.push_back(item);
                        }
                    }
                }

                string byteListLog;
                for (const auto& byte : byte_list) {
                    byteListLog.append(byte).append(" ");
                }
                spdlog::debug("byte_list: {}", byteListLog);

                hashTable.push_back(djb2(byte_list));
            }

            targetTable["hash_table"] = hashTable;
            targetTable["bbcount"] = {static_cast<uint32_t>(bb_count)};
            hashTables[target] = targetTable;

            for (const auto& hashData : hashTable) {
                stringstream ss;
                ss << hex << uppercase << setw(8) << setfill('0') << hashData;
                spdlog::info("hash data: 0x{}", ss.str());
            }
        }

        return hashTables;
    }
#endif

#ifdef ARCH_ARM32
    map<string, map<string, vector<uint32_t>>> HashCalculator::getHashTables() {
        map<string, map<string, vector<uint32_t>>> hashTables;

        for (const string& target : this->targets) {
            spdlog::info("===========================");
            spdlog::info("Generate \"{}\" Hash Table...", target);
            spdlog::info("===========================");

            vector<ObjdumpInfo> objdumpInfo;

            string data = objdumpOutputs[target];
            vector<string> splitData;
            boost::split(splitData, data, boost::is_any_of("\n"));

            boost::regex pattern(
                R"(^\s*([0-9a-fA-F]+):\s+([0-9a-fA-F]{8})\s+([\S ].*?)(?:\s+;\s+([0-9a-fA-F]+))?(?:\s+<.*>)?$)"
            );
            boost::smatch match;

            for(const auto& line : splitData){
                if(boost::regex_search(line, match, pattern)){
                    ObjdumpInfo info;
                    info.address        = match[1].str();
                    info.hex            = match[2].str();
                    info.disassemble    = match[3].str();
                    info.comment        = match[4].matched ? match[4].str() : "";

                    objdumpInfo.push_back(info);
                }
            }

            vector<ObjdumpInfo> filteredInfo;
            for(const auto& info : objdumpInfo){
                if(!info.comment.empty() 
                    && info.disassemble.find("ldr") != string::npos 
                    && info.disassemble.find("pc") != string::npos) {
                        filteredInfo.push_back(info);
                    }
            }

            boost::regex wordPattern(R"(\.word\s+(0x[0-9a-fA-F]+))");
            vector<string> bbRange;
            for(const auto& info : filteredInfo){
                for(const auto& orgInfo : objdumpInfo){
                    if(info.comment == orgInfo.address){
                        boost::smatch wordMatch;
                        if(boost::regex_search(orgInfo.disassemble, wordMatch, wordPattern)) {
                            long matchedAddr  = strtol(wordMatch[1].str().c_str(), NULL, 16);
                            long tgtStartAddr = strtol(objdumpInfo.begin()->address.c_str(), NULL, 16);
                            long tgtEndAddr   = strtol(objdumpInfo.back().address.c_str(), NULL, 16);
                            if(tgtStartAddr <= matchedAddr && matchedAddr <= tgtEndAddr){
                                string hexString = wordMatch[1].str().substr(2);
                                size_t nonZeroPos = hexString.find_first_not_of('0');
                                bbRange.push_back(hexString.substr(nonZeroPos));
                            }
                        }
                    }
                }
            }

            int bbCount = 0;
            vector<uint32_t> hashTable;
            for(int i = 0; i < bbRange.size(); i+=2){
                auto startAddr = strtol(bbRange[i].c_str(), NULL, 16);
                auto endAddr   = strtol(bbRange[i+1].c_str(), NULL, 16);
                vector<string> hexTable;

                for(const auto& info : objdumpInfo){
                    auto curAddr = strtol(info.address.c_str(), NULL, 16);
                    if(startAddr <= curAddr && curAddr < endAddr){
                        for(int i = info.hex.length() - 2; i >= 0; i -= 2) {
                            hexTable.push_back(info.hex.substr(i, 2));
                        }
                    }
                }

                bbCount++;
                hashTable.push_back(djb2(hexTable));
            }

            map<string, vector<uint32_t>> targetTable;
            targetTable["hash_table"] = hashTable;
            targetTable["bbcount"] = {static_cast<uint32_t>(bbCount)};
            hashTables[target] = targetTable;

            for (const auto& hashData : hashTable) {
                stringstream ss;
                ss << hex << uppercase << setw(8) << setfill('0') << hashData;
                spdlog::info("hash data: 0x{}", ss.str());
            }

            spdlog::info("======================");
        }

        return hashTables;
    }
#endif

}


