#include <iostream>
#include <sstream>
#include <string>

#include <boost/regex.hpp>
#include <boost/algorithm/string.hpp>

#include <spdlog/spdlog.h>
#include <spdlog/fmt/ranges.h>

#include "support/include/CSU_HashGenerator/HashGenerator.h"

namespace coontec {
    HashGenerator::HashGenerator(const std::string& filename) {
        bfd_init();
        openBfd(filename);
        loadSymbols();
    }

    HashGenerator::~HashGenerator() {
        if (symtab_) {
            free(symtab_);
        }
        if (abfd_) {
            bfd_close(abfd_);
        }
    }

    void HashGenerator::openBfd(const std::string& filename) {
        abfd_ = bfd_openr(filename.c_str(), nullptr);
        if (!abfd_) {
            throw std::runtime_error("Failed to open ELF file: " + filename);
        }

        if (!bfd_check_format(abfd_, bfd_object)) {
            bfd_close(abfd_);
            abfd_ = nullptr;
            throw std::runtime_error("Invalid ELF format.");
        }

        if (!(bfd_get_file_flags(abfd_) & HAS_SYMS)) {
            bfd_close(abfd_);
            abfd_ = nullptr;
            throw std::runtime_error("No symbols found.");
        }
    }

    void HashGenerator::loadSymbols() {
        long storage_needed = bfd_get_symtab_upper_bound(abfd_);
        if (storage_needed <= 0) {
            throw std::runtime_error("No symbol table.");
        }

        symtab_ = (asymbol**)malloc(storage_needed);
        symbol_count_ = bfd_canonicalize_symtab(abfd_, symtab_);
        if (symbol_count_ <= 0) {
            free(symtab_);
            symtab_ = nullptr;
            throw std::runtime_error("Failed to load symbols.");
        }
    }

    std::vector<string> HashGenerator::getHashTable(const std::string& functionName, size_t maxBytes) {
        bfd_vma func_vma = 0;
        asection* func_section = nullptr;
        bfd_size_type func_offset = 0;
        bfd_size_type func_size = 0;

        bool found = false;

        // 1. 함수 심볼 찾기
        for (long i = 0; i < symbol_count_; ++i) {
            asymbol* sym = symtab_[i];
            if (functionName == sym->name && (sym->flags & BSF_FUNCTION)) {
                func_vma = sym->value;
                func_section = sym->section;
                found = true;
                break;
            }
        }

        if (!found) {
            throw std::runtime_error("Function not found: " + functionName);
        }

        // 2. 함수 오프셋 계산
        func_offset = func_vma;  // sym->value는 섹션 내 offset

        // 3. 함수 크기 추정 (다음 심볼까지 거리)
        bfd_vma next_func_vma = func_section->size;
        for (long i = 0; i < symbol_count_; ++i) {
            asymbol* sym = symtab_[i];
            if ((sym->flags & BSF_FUNCTION) &&
                sym->section == func_section &&
                sym->value > func_vma &&
                sym->value < next_func_vma) {
                next_func_vma = sym->value;
            }
        }

        func_size = next_func_vma - func_vma;
        if (func_size > maxBytes) {
            func_size = maxBytes;
        }

        // 4. 섹션 데이터 전체 읽기 후, offset 위치에서 함수 바이트 추출
        std::vector<uint8_t> section_data(func_section->size);
        bfd_get_section_contents(abfd_, func_section, section_data.data(), 0, func_section->size);

        if (func_offset + func_size > func_section->size) {
            throw std::runtime_error("Function size exceeds section boundary.");
        }

        std::vector<uint8_t> func_bytes(section_data.begin() + func_offset,
                                    section_data.begin() + func_offset + func_size);

        auto djb2_hash = [](const std::vector<uint8_t>& data) -> uint32_t {
            uint32_t hash = 5381;
            for(uint8_t byte : data) {
                hash = ((hash << 5) + hash) ^ byte;
            }
            return hash;
        };

        uint32_t hash_value = djb2_hash(func_bytes);

        bfd_vma lma_base = bfd_section_lma(func_section);
        bfd_vma physical_start = lma_base + func_offset;
        bfd_vma physical_end = physical_start + func_size;

        vector<string> result;
        stringstream ss;

        ss << "0x" << hex << physical_start;
        result.push_back(ss.str());
        ss.str(""); ss.clear();

        ss << "0x" << hex << physical_end;
        result.push_back(ss.str());
        ss.str(""); ss.clear();

        ss << "0x" << hex << hash_value;
        result.push_back(ss.str());
        ss.str(""); ss.clear();

        spdlog::debug("---- Function: {}", functionName);
        spdlog::debug("------ Start Address: {}", result[0]);
        spdlog::debug("------ End Address: {}", result[1]);
        spdlog::debug("------ Hash: {}", result[2]);
        vector<string> hex_bytes_string;
        for(auto byte : func_bytes){
            hex_bytes_string.push_back(fmt::format("{:02X}", byte));
        }
        spdlog::debug("------ Bytes: {}", fmt::join(hex_bytes_string, " "));

        return result;
    }
}