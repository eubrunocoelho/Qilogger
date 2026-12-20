#include "KeyboardMonitor.h"

#include <windows.h>

KeyboardMonitor::KeyboardMonitor(
    KeyboardReader &reader,
    FileWriter &writer)
    : reader(reader), writer(writer) {}

void KeyboardMonitor::run()
{
    KeyEvent event{};

    while (true)
    {
        if (!reader.read(event))
            continue;

        if (event.pressed &&
            event.virtualKey == VK_ESCAPE)
        {
            break;
        }

        writer.write(event);
    }
}