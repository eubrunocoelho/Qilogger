#include <windows.h>
#include <filesystem>

#include "application/KeyboardMonitor.h"

int WINAPI wWinMain(
    HINSTANCE,
    HINSTANCE,
    LPWSTR,
    int)
{
    // Localiza o executável.
    wchar_t executablePath[MAX_PATH];

    GetModuleFileNameW(
        nullptr,
        executablePath,
        MAX_PATH);

    std::filesystem::path basePath =
        std::filesystem::path(executablePath).parent_path();

    KeyboardReader reader;

    // O FileWriter agora recebe o DIRETÓRIO, não o arquivo.
    FileWriter writer(basePath / "files");

    if (!writer.isOpen())
        return 1;

    KeyboardMonitor monitor(reader, writer);

    monitor.run();

    writer.close();

    return 0;
}