#include "KeyboardReader.h"

#include <windows.h>

bool KeyboardReader::read(KeyEvent &event)
{
    INPUT_RECORD input;
    DWORD eventsRead = 0;

    HANDLE console = GetStdHandle(STD_INPUT_HANDLE);

    if (!ReadConsoleInputW(
            console,
            &input,
            1,
            &eventsRead))
    {
        return false;
    }

    if (input.EventType != KEY_EVENT)
        return false;

    const KEY_EVENT_RECORD &key = input.Event.KeyEvent;

    event.virtualKey = key.wVirtualKeyCode;
    event.scanCode = key.wVirtualScanCode;
    event.character = key.uChar.UnicodeChar;
    event.pressed = key.bKeyDown;

    return true;
}
