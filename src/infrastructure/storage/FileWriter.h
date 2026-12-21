#ifndef FILE_WRITER_H
#define FILE_WRITER_H

#include <filesystem>
#include <fstream>
#include <chrono>
#include <string>

#include "domain/KeyEvent.h"

class FileWriter
{
private:
    std::filesystem::path directory; // pasta onde os arquivos são criados
    std::ofstream file;

    // Momento em que o arquivo atual foi criado.
    std::chrono::steady_clock::time_point fileCreatedAt;

    // Intervalo de rotação (2 minutos).
    static constexpr std::chrono::minutes ROTATION_INTERVAL{2};

    // Abre um novo arquivo com o nome baseado na data/hora atual
    // e escreve o cabeçalho.
    void openNewFile();

    // Gera o nome do arquivo no formato "DD-MM-YYYY HH-MM.txt".
    static std::string buildFileName(
        const std::tm &localTime);

    // Gera o cabeçalho "[DD/MM/YYYY HH:MM - QiLogger]".
    static std::string buildHeader(
        const std::tm &localTime);

public:
    explicit FileWriter(const std::filesystem::path &path);

    bool isOpen() const;

    // Verifica se é hora de rotacionar e escrever o evento.
    void write(const KeyEvent &event);

    void close();
};

#endif