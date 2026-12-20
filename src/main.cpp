#include <iostream>
#include <filesystem>
#include <windows.h>

#include "application/KeyboardMonitor.h"

int main()
{
    SetConsoleOutputCP(CP_UTF8);

    // Locate the executable.
    wchar_t executablePath[MAX_PATH];

    GetModuleFileNameW(
        nullptr,
        executablePath,
        MAX_PATH);

    std::filesystem::path basePath =
        std::filesystem::path(executablePath).parent_path();

    // Instantiate the components.
    KeyboardReader reader;

    FileWriter writer(
        basePath / "files" / "keyboard.txt");

    if (!writer.isOpen())
    {
        std::cerr << "Erro ao abrir o arquivo!" << std::endl;

        return 1;
    }

    KeyboardMonitor monitor(reader, writer);

    std::cout << "Monitor iniciado." << std::endl;
    std::cout << "Pressione ESC para encerrar." << std::endl;

    monitor.run();

    writer.close();

    std::cout << "Monitor encerrado." << std::endl;

    return 0;
}