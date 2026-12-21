#include "KeyboardReader.h"

#include <windows.h>

KeyboardReader *KeyboardReader::instance = nullptr;

KeyboardReader::KeyboardReader()
{
    instance = this;
}

KeyboardReader::~KeyboardReader()
{
    stop();
    if (instance == this)
        instance = nullptr;
}

bool KeyboardReader::start(Callback cb)
{
    callback = std::move(cb);

    hook = SetWindowsHookExW(
        WH_KEYBOARD_LL,
        hookProc,
        GetModuleHandleW(nullptr),
        0);

    return hook != nullptr;
}

void KeyboardReader::stop()
{
    if (hook)
    {
        UnhookWindowsHookEx(hook);
        hook = nullptr;
    }
}

void KeyboardReader::pumpMessages()
{
    MSG msg;
    while (GetMessageW(&msg, nullptr, 0, 0))
    {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }
}

LRESULT CALLBACK KeyboardReader::hookProc(
    int nCode,
    WPARAM wParam,
    LPARAM lParam)
{
    if (nCode == HC_ACTION && instance)
    {
        const KBDLLHOOKSTRUCT *kb =
            reinterpret_cast<KBDLLHOOKSTRUCT *>(lParam);

        KeyEvent event{};
        event.virtualKey = static_cast<std::uint16_t>(kb->vkCode);
        event.scanCode = static_cast<std::uint16_t>(kb->scanCode);
        event.character = 0; // hook de baixo nível não fornece Unicode
        event.pressed = (wParam == WM_KEYDOWN || wParam == WM_SYSKEYDOWN);

        // O callback apenas enfileira - não pode bloquear
        if (instance->callback)
            instance->callback(event);
    }

    return CallNextHookEx(nullptr, nCode, wParam, lParam);
}