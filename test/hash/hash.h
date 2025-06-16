#pragma once

#include <bfd.h>
#include <string>
#include <vector>
#include <stdexcept>
#include <memory>
#include <iostream>

extern "C" {
#include <bfd.h>
}

class ElfFunctionReader {
public:
    explicit ElfFunctionReader(const std::string& filename);
    ~ElfFunctionReader();

    std::vector<uint8_t> getFunctionBytes(const std::string& functionName, size_t maxBytes = 64);

private:
    bfd* abfd_ = nullptr;
    asymbol** symtab_ = nullptr;
    long symbol_count_ = 0;

    void openBfd(const std::string& filename);
    void loadSymbols();
};
