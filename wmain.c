#include <Windows.h>
#include <stdio.h>

#define SEED 0xEDB88320

char _toUpper(char ch)
{
    return (ch>='a' && ch <='z') ? ch - 32: ch;
    
}

unsigned int chash(wchar_t* str) {
    unsigned int byte, mask, crc = 0xFFFFFFFF;
    int i = 0, j = 0;
    int len = lstrlenW(str);
    for (i = 0; i < len; i++) {
        char upperChar = _toUpper((char)str[i]);
        byte = (unsigned int)upperChar;

        crc = crc ^ byte;

        for (j = 7; j >= 0; j--) {
            mask = -1 * (crc & 1);
            crc = (crc >> 1) ^ (SEED & mask);
        }
    }
    return ~crc;
}

BOOL CreateProcessViaHashing(
    unsigned int lpApplicationNameHash,
    LPWSTR lpCommandLine,
    LPSECURITY_ATTRIBUTES lpProcessAttributes,
    LPSECURITY_ATTRIBUTES lpThreadAttributes,
    BOOL bInheritHandles,
    DWORD dwCreationFlags,
    LPVOID lpEnvironment,
    LPCWSTR lpCurrentDirectory,
    LPSTARTUPINFOW lpStartupInfo,
    LPPROCESS_INFORMATION lpProcessInformation
) {
    WIN32_FIND_DATAW test;
    HANDLE hFile1 = FindFirstFileW(L"c:\\windows\\system32\\*.exe", &test);

    if (hFile1 == INVALID_HANDLE_VALUE) {
        return FALSE;
    }

    do {
        if (lpApplicationNameHash == chash(test.cFileName)) {
            int fullPathLen = lstrlenW(L"c:\\windows\\system32\\") + lstrlenW(test.cFileName) + 1;
            LPWSTR fullPath = (LPWSTR)HeapAlloc(GetProcessHeap(), HEAP_ZERO_MEMORY, fullPathLen * sizeof(WCHAR));
            if (fullPath == NULL) {
                FindClose(hFile1);
                return FALSE;
            }

            // Combine path and filename
            lstrcpyW(fullPath, L"c:\\windows\\system32\\");
            lstrcatW(fullPath, test.cFileName);

            if (CreateProcessW(fullPath, lpCommandLine, lpProcessAttributes, lpThreadAttributes, bInheritHandles, dwCreationFlags, lpEnvironment, lpCurrentDirectory, lpStartupInfo, lpProcessInformation)) {
                HeapFree(GetProcessHeap(), HEAP_ZERO_MEMORY, fullPath);
                FindClose(hFile1);
                return TRUE;
            }
            else {
                HeapFree(GetProcessHeap(), HEAP_ZERO_MEMORY, fullPath);
                FindClose(hFile1);
                return FALSE;
            }
        }
    } while (FindNextFileW(hFile1, &test));

    FindClose(hFile1);
    return FALSE;
}

int main() {
    STARTUPINFOW si;
    PROCESS_INFORMATION pi;
    ZeroMemory(&si, sizeof(si));
    si.cb = sizeof(si);
    ZeroMemory(&pi, sizeof(pi));

    if (!CreateProcessViaHashing(0xD8279C92, NULL, NULL, NULL, NULL, NULL, NULL, NULL, &si, &pi)) {
        return 1;
    }
    CloseHandle(pi.hProcess);
    CloseHandle(pi.hThread);
    
    return 0;
}
