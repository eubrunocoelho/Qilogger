#ifndef KEY_EVENT_H
#define KEY_EVENT_H

#include <cstdint>

struct KeyEvent
{
    std::uint16_t virtualKey;
    std::uint16_t scanCode;
    char32_t character;
    bool pressed;
};

#endif