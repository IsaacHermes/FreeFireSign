#include "Process.hpp"
#include <tlhelp32.h>

namespace memory {
    DWORD find_process_by_name(const std::wstring& process_name) {
        DWORD process_id = 0;
        HANDLE snapshot = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
        if (snapshot != INVALID_HANDLE_VALUE) {
            PROCESSENTRY32W process_entry;
            process_entry.dwSize = sizeof(PROCESSENTRY32W);
            if (Process32FirstW(snapshot, &process_entry)) {
                do {
                    if (_wcsicmp(process_entry.szExeFile, process_name.c_str()) == 0) {
                        process_id = process_entry.th32ProcessID;
                        break;
                    }
                } while (Process32NextW(snapshot, &process_entry));
            }
            CloseHandle(snapshot);
        }
        return process_id;
    }

    HANDLE open_process(DWORD process_id) {
        // Acesso necessario para VirtualQueryEx e ReadProcessMemory
        return OpenProcess(PROCESS_VM_READ | PROCESS_QUERY_INFORMATION, FALSE, process_id);
    }
}
