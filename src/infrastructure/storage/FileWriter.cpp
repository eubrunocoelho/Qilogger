#include "FileWriter.h"

#include <iomanip>

FileWriter::FileWriter(const std::filesystem::path &path)
{
    std::filesystem::create_directories(path.parent_path());

    file.open(path, std::ios::app);
}

bool FileWriter::isOpen() const
{
    return file.is_open() && file.good();
}

void FileWriter::write(const KeyEvent &event)
{
    if (!file)
        return;

    file << (event.pressed ? "PRESSED" : "RELEASED")
         << " | VK: " << event.virtualKey
         << " | SCAN: " << event.scanCode
         << " | CHAR: U+"
         << std::hex
         << static_cast<std::uint32_t>(event.character)
         << std::dec
         << '\n';

    file.flush();
}

void FileWriter::close()
{
    if (file.is_open())
        file.close();
}