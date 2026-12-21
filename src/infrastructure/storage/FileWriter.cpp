#include "FileWriter.h"

#include "infrastructure/keyboard/KeyboardMapper.h"

#include <iomanip>
#include <cstdint>
#include <ctime>
#include <sstream>

namespace
{
    // Obtém a hora local atual como std::tm.
    std::tm getLocalTime()
    {
        const std::time_t now = std::time(nullptr);
        std::tm local{};
        localtime_s(&local, &now);
        return local;
    }

    // Formata o std::tm com um formato strftime.
    std::string formatTime(
        const std::tm &tm,
        const char *format)
    {
        char buffer[64] = {};
        std::strftime(buffer, sizeof(buffer), format, &tm);
        return buffer;
    }
}

FileWriter::FileWriter(const std::filesystem::path &directory) : directory(directory)
{
    std::filesystem::create_directories(directory);
    openNewFile();
}

void FileWriter::openNewFile()
{
    // Fecha o arquivo anterior, se estiver aberto.
    if (file.is_open())
        file.close();

    const std::tm now = getLocalTime();

    const std::string fileName = buildFileName(now);
    const std::filesystem::path fullPath = directory / fileName;

    file.open(fullPath, std::ios::app);

    if (!file.is_open())
        return;

    // Escreve o cabeçalho no topo do arquivo.
    file << buildHeader(now) << '\n';
    file.flush();

    fileCreatedAt = std::chrono::steady_clock::now();
}

std::string FileWriter::buildFileName(const std::tm &localTime)
{
    // "DD-MM-YY HH-MM.txt"
    // (dois pontos são inválidos no nome de arquivo do Windows)
    return formatTime(localTime, "%d-%m-%Y %H-%M") + ".txt";
}

std::string FileWriter::buildHeader(const std::tm &localTime)
{
    // "[DD/MM/YYYY HH:MM - QiLogger]"
    return "[" + formatTime(localTime, "%d/%m/%Y %H:%M") + " - QiLogger]";
}

bool FileWriter::isOpen() const
{
    return file.is_open() && file.good();
}

void FileWriter::write(const KeyEvent &event)
{
    if (!file)
        return;

    // Verifica se passou o intervalo de rotação.
    const auto now = std::chrono::steady_clock::now();
    if (now - fileCreatedAt >= ROTATION_INTERVAL)
    {
        openNewFile();
        if (!file)
            return;
    }

    const std::string keyName =
        KeyboardMapper::toKeyName(event);

    file << (event.pressed ? "PRESSED" : "RELEASED")
         << " | VK: " << event.virtualKey
         << " | SCAN: " << event.scanCode
         << " | CHAR: U+"
         << std::hex
         << static_cast<std::uint32_t>(event.character)
         << std::dec
         << " | KEY: " << keyName
         << '\n';

    file.flush();
}

void FileWriter::close()
{
    if (file.is_open())
        file.close();
}