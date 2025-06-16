#include "hash.h"
#include <iostream>
#include <iomanip>

int main() {
    try {
        ElfFunctionReader reader("test_org");
        auto bytes = reader.getFunctionBytes("main");

        std::cout << "Function bytes:\n";
        for (size_t i = 0; i < bytes.size(); ++i) {
            std::cout << std::hex << std::setw(2) << std::setfill('0')
                      << static_cast<int>(bytes[i]) << " ";
            if ((i + 1) % 16 == 0) std::cout << "\n";
        }
        std::cout << std::endl;
    } catch (const std::exception& ex) {
        std::cerr << "Error: " << ex.what() << "\n";
    }

    return 0;
}
