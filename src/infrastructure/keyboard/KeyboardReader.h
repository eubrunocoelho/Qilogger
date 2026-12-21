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

    // Instala o hook global de teclado.
    bool start(Callback callback);

    // Remove o hook.
    void stop();

    // Deve ser chamado periodicamente (ou usar GetMessage) para
    // bombear mensagens do thread que instalou o hook.
    void pumpMessages();

private:
    static LRESULT CALLBACK hookProc(int nCode, WPARAM wParam, LPARAM lParam);

    HHOOK hook = nullptr;
    Callback callback;

    // Último caractere visto por virtualKey, para reutilizar no release.
    std::unordered_map<std::uint16_t, char32_t> lastChar;

    static KeyboardReader *instance;
};

#endif