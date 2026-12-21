#include "KeyboardReader.h"

#include <windows.h>
#include <array>

KeyboardReader *KeyboardReader::instance = nullptr;

namespace
{
    // Converte um vkCode + scanCode em caractere Unicode,
    // respeitando layout, Shift e Caps Lock.
    char32_t vkToChar(std::uint16_t vkCode, std::uint16_t scanCode)
    {
        std::array<BYTE, 256> keyState{};
        if (!GetKeyboardState(keyState.data()))
            return 0;

        wchar_t buffer[8] = {};

        const int result = ToUnicodeEx(
            vkCode,
            scanCode,
            keyState.data(),
            buffer,
            static_cast<int>(std::size(buffer)),
            0,
            GetKeyboardLayout(0));

        if (result <= 0)
            return 0;

        const wchar_t wc = buffer[0];
        if (wc == 0)
            return 0;

        return static_cast<char32_t>(wc);
    }
}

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
        event.pressed = (wParam == WM_KEYDOWN || wParam == WM_SYSKEYDOWN);

        if (event.pressed)
        {
            // No press, converte o caractere respeitando Shift/Caps Lock.
            event.character = vkToChar(event.virtualKey, event.scanCode);

            if (event.character != 0)
                instance->lastChar[event.virtualKey] = event.character;
        }
        else
        {
            // No release, reutiliza o último caractere visto para esta tecla.
            // Isso garante que o nome da tecla (ex.: 'a' vs 'A') apareça
            // também no evento de soltura.
            auto it = instance->lastChar.find(event.virtualKey);
            event.character = (it != instance->lastChar.end()) ? it->second : 0;
        }

        // O callback apenas enfileira - não pode bloquear
        if (instance->callback)
            instance->callback(event);
    }

    return CallNextHookEx(nullptr, nCode, wParam, lParam);
}