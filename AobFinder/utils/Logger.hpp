#pragma once
#include <iostream>
#include <iomanip>
#include <string>
#include "XorStr.hpp"

namespace utils {
    inline void log_info(const std::string& message) {
        std::cout << "[*] " << message << std::endl;
    }

    inline void log_separator() {
        std::cout << "----------------------------" << std::endl;
    }

    inline void log_offset(const std::string& label, const std::string& name, long long offset) {
        // Exibe o offset formatado (suporta offsets negativos da engine do cheat)
        std::cout << label << std::left << std::setw(16) << name << " = ";
        if (offset >= 0) {
            std::cout << "0x" << std::hex << std::uppercase << offset;
        } else {
            std::cout << "-0x" << std::hex << std::uppercase << (-offset);
        }
        std::cout << ";" << std::dec << std::endl;
    }
}
