#ifndef FILE_WRITER_H
#define FILE_WRITER_H

#include <filesystem>
#include <fstream>
#include "domain/KeyEvent.h"

class FileWriter
{
private:
    std::ofstream file;

public:
    explicit FileWriter(const std::filesystem::path &path);

    bool isOpen() const;

    void write(const KeyEvent &event);

    void close();
};

#endif