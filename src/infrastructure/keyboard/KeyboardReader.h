#ifndef KEYBOARD_READER_H
#define KEYBOARD_READER_H

#include "domain/KeyEvent.h"

class KeyboardReader
{
public:
    bool read(KeyEvent &event);
};

#endif