#include "Scanner.hpp"
#include <sstream>
#include <thread>
#include <mutex>
#include <future>

namespace memory {
    Signature parse_signature(const std::string& sig_str) {
        Signature sig;
        std::stringstream ss(sig_str);
        std::string token;
        while (ss >> token) {
            if (token == "?" || token == "??") {
                sig.pattern.push_back(0x00);
                sig.mask.push_back(0x00);
            } else {
                unsigned char val = static_cast<unsigned char>(std::stoul(token, nullptr, 16));
                sig.pattern.push_back(val);
                sig.mask.push_back(0xFF);
            }
        }
        return sig;
    }

    std::vector<MEMORY_BASIC_INFORMATION> Scanner::get_readable_regions() {
        std::vector<MEMORY_BASIC_INFORMATION> regions;
        unsigned char* address = nullptr;
        MEMORY_BASIC_INFORMATION mbi;

        // Faixa de memoria em user mode
        #ifdef _WIN64
        unsigned char* max_address = reinterpret_cast<unsigned char*>(0x7FFFFFFFFFFF);
        #else
        unsigned char* max_address = reinterpret_cast<unsigned char*>(0x7FFFFFFF);
        #endif

        while (address < max_address && VirtualQueryEx(process_handle, address, &mbi, sizeof(mbi)) == sizeof(mbi)) {
            // So nos interessa memoria alocada e com permissao de escrita/leitura
            if (mbi.State == MEM_COMMIT && 
                (mbi.Protect == PAGE_READWRITE || mbi.Protect == PAGE_EXECUTE_READWRITE)) {
                regions.push_back(mbi);
            }
            address += mbi.RegionSize;
        }
        return regions;
    }

    void Scanner::scan_region(const MEMORY_BASIC_INFORMATION& region, const Signature& signature, std::vector<unsigned char*>& results, std::mutex& results_mutex) {
        std::vector<unsigned char> buffer(region.RegionSize);
        SIZE_T bytes_read = 0;

        if (ReadProcessMemory(process_handle, region.BaseAddress, buffer.data(), region.RegionSize, &bytes_read) && bytes_read > 0) {
            size_t pattern_len = signature.pattern.size();
            if (bytes_read >= pattern_len) {
                // AoB Scan classico com suporte a wildcard (??)
                for (size_t i = 0; i <= bytes_read - pattern_len; ++i) {
                    bool match = true;
                    for (size_t j = 0; j < pattern_len; ++j) {
                        if ((buffer[i + j] & signature.mask[j]) != (signature.pattern[j] & signature.mask[j])) {
                            match = false;
                            break;
                        }
                    }
                    if (match) {
                        std::lock_guard<std::mutex> lock(results_mutex);
                        results.push_back(reinterpret_cast<unsigned char*>(region.BaseAddress) + i);
                    }
                }
            }
        }
    }

    std::vector<unsigned char*> Scanner::scan(const Signature& signature) {
        std::vector<MEMORY_BASIC_INFORMATION> regions = get_readable_regions();
        std::vector<unsigned char*> results;
        std::mutex results_mutex;
        std::vector<std::thread> threads;

        // Reparte as paginas de memoria entre as threads disponiveis
        unsigned int thread_count = std::thread::hardware_concurrency();
        if (thread_count == 0) thread_count = 4;

        for (unsigned int t = 0; t < thread_count; ++t) {
            threads.emplace_back([this, &regions, &signature, &results, &results_mutex, t, thread_count]() {
                for (size_t i = t; i < regions.size(); i += thread_count) {
                    scan_region(regions[i], signature, results, results_mutex);
                }
            });
        }

        for (auto& thread : threads) {
            if (thread.joinable()) {
                thread.join();
            }
        }

        return results;
    }
}
