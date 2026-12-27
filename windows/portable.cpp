// Windows x64 portable console entry point. Keep the caller's working directory.
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <cstdio>
#include <string>

int wmain() {
    wchar_t file[32768];
    const DWORD size = GetModuleFileNameW(nullptr, file, 32768);
    if (!size || size >= 32768) return 2;
    const std::wstring path(file, size);
    const auto root = path.substr(0, path.find_last_of(L'\\') + 1);
    const auto python = root + L"runtime\\python.exe";

    // Forward the original argument string, including quotes and backslashes.
    const wchar_t* args = GetCommandLineW();
    bool quoted = false;
    while (*args && (quoted || (*args != L' ' && *args != L'\t'))) {
        if (*args == L'"') quoted = !quoted;
        ++args;
    }
    auto command = L"\"" + python + L"\" -I -B -X utf8 -m prcontract" + args;
    STARTUPINFOW startup{};
    startup.cb = sizeof(startup);
    PROCESS_INFORMATION process{};
    if (!CreateProcessW(python.c_str(), command.data(), nullptr, nullptr, TRUE,
                        0, nullptr, nullptr, &startup, &process)) {
        std::fwprintf(stderr, L"Cannot start prcontract (Windows error %lu). Extract the entire ZIP.\n",
                      GetLastError());
        return 2;
    }
    CloseHandle(process.hThread);
    DWORD code = 2;
    if (WaitForSingleObject(process.hProcess, INFINITE) == WAIT_OBJECT_0)
        GetExitCodeProcess(process.hProcess, &code);
    CloseHandle(process.hProcess);
    return static_cast<int>(code);
}
