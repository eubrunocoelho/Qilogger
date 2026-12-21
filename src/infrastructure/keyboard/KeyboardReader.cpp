#include "KeyboardReader.h"

#include <windows.h>
#include <array>

KeyboardReader *KeyboardReader::instance = nullptr;

namespace
{
    // Resultado da tradução de uma tecla
    struct Translation
    {
        char32_t character = 0; // caractere final (composto ou normal)
        bool isDeadKey = false; // true se esta tecla é uma dead key
        char32_t deadChar = 0;  // caractere da dead key em si (ex.: ´)
    };

    Translation translateKey(
        std::uint16_t vkCode,
        std::uint16_t scanCode)
    {
        Translation result;

        std::array<BYTE, 256> keyState{};
        if (!GetKeyboardState(keyState.data()))
            return result;

        wchar_t buffer[8] = {};

        // Flag 0x4: não alterar o estado do teclado (evita corromper dead keys)
        const int ret = ToUnicodeEx(
            vkCode,
            scanCode,
            keyState.data(),
            buffer,
            static_cast<int>(std::size(buffer)),
            0x4,
            GetKeyboardLayout(0));

        if (ret < 0)
        {
            // Dead key: buffer[0] contém a representação espaçada da dead key
            result.isDeadKey = true;
            result.deadChar = static_cast<char32_t>(buffer[0]);
            result.character = 0;
        }
        else if (ret > 0)
        {
            // Caractere normal ou composto
            result.character = static_cast<char32_t>(buffer[0]);
        }

        return result;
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
        event.pressed = (wParam == WM_KEYDOWN ||
                         wParam == WM_SYSKEYDOWN);

        if (event.pressed)
        {
            Translation tr = translateKey(event.virtualKey, event.scanCode);

            if (tr.isDeadKey)
            {
                // Esta tecla é uma dead key.
                // Registra o caractere da dead key para exibição (ex.: ´)
                // e guarda o estado pendente.
                instance->pendingDeadKey = tr.deadChar;
                event.character = tr.deadChar;
            }
            else if (instance->pendingDeadKey != 0 && tr.character != 0)
            {
                // Há dead key pendente e esta tecla produziu caractere composto.
                // ToUnicodeEx já retornou o caractere composto (ex.: á).
                event.character = tr.character;
                instance->pendingDeadKey = 0;
            }
            else
            {
                // Tecla normal.
                event.character = tr.character;
            }

            if (event.character != 0)
                instance->lastChar[event.virtualKey] = event.character;
        }
        else
        {
            // Release: reutiliza o último caractere visto.
            auto it = instance->lastChar.find(event.virtualKey);
            event.character = (it != instance->lastChar.end()) ? it->second : 0;
        }

        if (instance->callback)
            instance->callback(event);
    }

    return CallNextHookEx(nullptr, nCode, wParam, lParam);
}