#pragma once
#include <windows.h>
#include <vector>
#include <string>
#include <mutex>

namespace memory {
    struct Signature {
        std::vector<unsigned char> pattern;
        std::vector<unsigned char> mask; // 0xFF para correspondencia exata, 0x00 para wildcard (??)
    };

    // Converte a string da assinatura ("00 00 80 3F ?? ??") para bytes/mask
    Signature parse_signature(const std::string& sig_str);

    class Scanner {
    private:
        HANDLE process_handle;

        // Pega as paginas validas da memoria do emulador (MEM_COMMIT + RW)
        std::vector<MEMORY_BASIC_INFORMATION> get_readable_regions();

        // Escaneia uma pagina especifica
        void scan_region(const MEMORY_BASIC_INFORMATION& region, const Signature& signature, std::vector<unsigned char*>& results, std::mutex& results_mutex);

    public:
        Scanner(HANDLE handle) : process_handle(handle) {}

        // Dispara a busca em paralelo usando todas as threads do processador
        std::vector<unsigned char*> scan(const Signature& signature);
    };
}
