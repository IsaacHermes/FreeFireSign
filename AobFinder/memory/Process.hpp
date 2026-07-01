#pragma once
#include <windows.h>
#include <string>

namespace memory {
    // Busca o PID do processo alvo
    DWORD find_process_by_name(const std::wstring& process_name);

    // Abre o processo com permissao de RPM e Query
    HANDLE open_process(DWORD process_id);
}
