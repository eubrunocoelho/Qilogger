#ifndef KEYBOARD_MONITOR_H
#define KEYBOARD_MONITOR_H

#include "infrastructure/keyboard/KeyboardReader.h"
#include "infrastructure/storage/FileWriter.h"

class KeyboardMonitor
{
private:
    KeyboardReader &reader;
    FileWriter &writer;

public:
    KeyboardMonitor(
        KeyboardReader &reader,
        FileWriter &writer);

    void run();
};

#endif