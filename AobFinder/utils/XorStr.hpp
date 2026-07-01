#pragma once
#include <string>
#include <vector>

namespace utils {
    // Algoritmo XOR com chave dinamica do Shayan (i % 52) + 56
    inline std::string decrypt(const std::vector<unsigned char>& bytes) {
        std::string result;
        result.reserve(bytes.size());
        for (size_t i = 0; i < bytes.size(); ++i) {
            result.push_back(static_cast<char>(bytes[i] ^ ((i % 52) + 56)));
        }
        return result;
    }
}
