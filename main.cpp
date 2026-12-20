
#include <iostream>
#include <fstream>
#include <windows.h>
#include <filesystem>
#include <iomanip>

int main()
{
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    // Localiza o diretório do executável
    wchar_t executablePath[MAX_PATH];

    GetModuleFileNameW(
        nullptr,
        executablePath,
        MAX_PATH);

    std::filesystem::path exeDirectory =
        std::filesystem::path(executablePath).parent_path();

    // Define o diretório e o arquivo de registro
    std::filesystem::path filesDirectory =
        exeDirectory / "files";

    std::filesystem::create_directories(filesDirectory);

    std::filesystem::path logPath =
        filesDirectory / "teclado.txt";

    // Abre o arquivo para acrescentar registros
    std::ofstream log(logPath, std::ios::app);

    if (!log)
    {
        std::cerr << "Erro ao abrir arquivo de registro!"
                  << std::endl;
        return 1;
    }

    HANDLE input = GetStdHandle(STD_INPUT_HANDLE);

    if (input == INVALID_HANDLE_VALUE)
    {
        std::cerr << "Erro ao acessar o terminal!"
                  << std::endl;
        return 1;
    }

    std::cout << "Monitor de teclado iniciado." << std::endl;
    std::cout << "Pressione ESC para encerrar." << std::endl;

    INPUT_RECORD event;
    DWORD eventsRead = 0;

    log << "=== Monitoramento iniciado ===" << std::endl;

    bool running = true;

    while (running)
    {
        if (!ReadConsoleInputW(
                input,
                &event,
                1,
                &eventsRead))
        {
            std::cerr << "Erro na leitura do teclado!"
                      << std::endl;
            break;
        }

        if (event.EventType != KEY_EVENT)
            continue;

        KEY_EVENT_RECORD key = event.Event.KeyEvent;

        // Registra somente eventos de tecla pressionada
        if (!key.bKeyDown)
            continue;

        log << "VK: 0x"
            << std::hex
            << std::uppercase
            << key.wVirtualKeyCode

            << " | SCAN: 0x"
            << key.wVirtualScanCode

            << " | Unicode: U+"
            << static_cast<unsigned int>(
                   key.uChar.UnicodeChar)

            << std::dec
            << std::endl;

        log.flush();

        if (key.wVirtualKeyCode == VK_ESCAPE)
        {
            running = false;
        }
    }

    log << "=== Monitoramento encerrado ==="
        << std::endl;

    log.close();

    std::cout << "Monitoramento encerrado." << std::endl;

    return 0;
}
