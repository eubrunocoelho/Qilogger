#ifndef KEYBOARD_READER_H
#define KEYBOARD_READER_H

#include "domain/KeyEvent.h"
#include <windows.h>
#include <functional>
#include <unordered_map>

class KeyboardReader
{
public:
    using Callback = std::function<void(const KeyEvent &)>;

    KeyboardReader();
    ~KeyboardReader();

    bool start(Callback callback);
    void stop();
    void pumpMessages();

private:
    static LRESULT CALLBACK hookProc(int nCode, WPARAM wParam, LPARAM lParam);

    HHOOK hook = nullptr;
    Callback callback;

    // Último caractere visto por virtualKey, para reutilizar no release.
    std::unordered_map<std::uint16_t, char32_t> lastChar;

    // Dead key pendente (ex.: '´' aguardando 'a' para virar 'á').
    // 0 = nenhuma dead key pendente.
    char32_t pendingDeadKey = 0;

    static KeyboardReader *instance;
};

#endif