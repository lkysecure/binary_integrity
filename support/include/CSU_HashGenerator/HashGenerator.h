#ifndef CSC_CODEINTEGRITY_HASH_GENERATOR_H
#define CSC_CODEINTEGRITY_HASH_GENERATOR_H

#include <bfd.h>
#include <string>
#include <vector>
#include <stdexcept>
#include <memory>
#include <iostream>

extern "C" {
#include <bfd.h>
}

using namespace std;

namespace coontec {
    class HashGenerator {
    public:
        explicit HashGenerator(const std::string& filename);
        ~HashGenerator();

        vector<string> getHashTable(const string& functionName, size_t maxBytes = 1024);

    private:
        bfd* abfd_ = nullptr;
        asymbol** symtab_ = nullptr;
        long symbol_count_ = 0;

        void openBfd(const string& filename);
        void loadSymbols();
    };
}

#endif //CSC_CODEINTEGRITY_HASH_GENERATOR_H