#include <iostream>
#include <vector>
#include <string>
#include <windows.h>
#include "memory/Process.hpp"
#include "memory/Scanner.hpp"
#include "utils/Logger.hpp"
#include "utils/XorStr.hpp"

// Strings criptografadas do binario original (descriptografadas via XOR)
const std::vector<unsigned char> ENC_TITLE = { 0x79, 0x50, 0x57, 0x79, 0x53, 0x49, 0x1e, 0x79, 0x29, 0x2f, 0x26, 0x26, 0x36 }; // "AimBot Finder "
const std::vector<unsigned char> ENC_LABEL_AIMBOT = { 0x63, 0x13, 0x67, 0x1b, 0x7d, 0x74, 0x73, 0x7d, 0x0f, 0x15, 0x62, 0x43 }; // "[*] AIMBOT  "
const std::vector<unsigned char> ENC_LABEL_READ = { 0x63, 0x13, 0x67, 0x1b, 0x6e, 0x78, 0x7f, 0x7b, 0x60, 0x7b, 0x62, 0x43 }; // "[*] READ :  "
const std::vector<unsigned char> ENC_EXIT_MSG = {
    0x32, 0x69, 0x48, 0x5e, 0x4f, 0x4e, 0x1e, 0x7a, 0x2e, 0x35, 0x27, 0x31, 0x64, 0x31, 0x29, 0x67,
    0x2d, 0x31, 0x23, 0x3f, 0x62, 0x63, 0x60, 0x4f // "\nPress Enter to exit..."
};

struct ScanTarget {
    std::string name;
    std::string signature;
    bool is_aimbot_label;
};

int main() {
    // Inicializa console e define titulo descriptografado
    std::string title = utils::decrypt(ENC_TITLE);
    SetConsoleTitleA(title.c_str());

    utils::log_separator();
    utils::log_info(title);
    utils::log_separator();

    // Tenta achar o processo do BlueStacks
    utils::log_info("Procurando emulador (HD-Player.exe)...");
    DWORD pid = memory::find_process_by_name(L"HD-Player.exe");
    if (pid == 0) {
        utils::log_info("Processo HD-Player.exe nao encontrado. Certifique-se de que o BlueStacks esta aberto.");
        std::cout << utils::decrypt(ENC_EXIT_MSG);
        std::cin.get();
        return 1;
    }

    // Pega o handle do processo
    HANDLE process_handle = memory::open_process(pid);
    if (process_handle == NULL) {
        utils::log_info("Failed to open target process.");
        std::cout << utils::decrypt(ENC_EXIT_MSG);
        std::cin.get();
        return 1;
    }

    utils::log_info("Conectado ao processo HD-Player.exe com sucesso!");
    utils::log_separator();

    // Assinaturas padrao (AoB) para buscar os ossos do jogador no Free Fire
    // Podem ser atualizadas conforme a versao da engine ou do jogo
    std::vector<ScanTarget> targets = {
        { "COLLIDER",      "00 00 80 3F 00 00 80 3F 00 00 80 3F ? ? ? ? 00 00 80 3F", false },
        { "HEAD",          "00 00 80 3F ? ? ? ? 00 00 80 3F 00 00 80 3F 00 00 80 3F", true },
        { "NECK",          "00 00 80 3F ? ? ? ? ? ? ? ? 00 00 80 3F 00 00 80 3F", true },
        { "LeftShoulder",  "00 00 80 3F 00 00 80 3F ? ? ? ? 00 00 80 3F", true },
        { "RightShoulder", "00 00 80 3F 00 00 80 3F 00 00 80 3F ? ? ? ?", true }
    };

    memory::Scanner scanner(process_handle);
    std::string label_aimbot = utils::decrypt(ENC_LABEL_AIMBOT);
    std::string label_read = utils::decrypt(ENC_LABEL_READ);

    // Roda a busca paralela em todas as assinaturas e loga na tela
    utils::log_info("Iniciando escaneamento de memoria (AoBScan)...");
    utils::log_separator();

    for (const auto& target : targets) {
        memory::Signature sig = memory::parse_signature(target.signature);
        std::vector<unsigned char*> results = scanner.scan(sig);

        std::string active_label = target.is_aimbot_label ? label_aimbot : label_read;

        if (results.empty()) {
            std::cout << active_label << std::left << std::setw(16) << target.name << " = NOT FOUND" << std::endl;
        } else {
            // Se achar, printa o primeiro offset encontrado
            utils::log_offset(active_label, target.name, reinterpret_cast<long long>(results[0]));
        }
    }

    utils::log_separator();
    utils::log_info("Escaneamento concluido.");
    
    // Limpa o handle e espera o Enter pra fechar a janela
    CloseHandle(process_handle);

    std::cout << utils::decrypt(ENC_EXIT_MSG);
    std::cin.get();
    return 0;
}
