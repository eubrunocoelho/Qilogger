#ifndef KEYBOARD_MAPPER_H
#define KEYBOARD_MAPPER_H

#include <string>

#include "domain/KeyEvent.h"

class KeyboardMapper
{
public:
    static std::string toKeyName(const KeyEvent &event);
};

#endif