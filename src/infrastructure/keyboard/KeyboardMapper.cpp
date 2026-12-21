#include "KeyboardMapper.h"

#include <windows.h>
#include <cstdint>
#include <string>

namespace
{
    std::string unicodeToUtf8(char32_t character)
    {
        std::string result;

        if (character <= 0x7F)
        {
            result += static_cast<char>(character);
        }
        else if (character <= 0x7FF)
        {
            result += static_cast<char>(0xC0 | (character >> 6));
            result += static_cast<char>(0x80 | (character & 0x3F));
        }
        else if (character <= 0xFFFF)
        {
            if (character >= 0xD800 && character <= 0xDFFF)
                return "UNKNOWN";

            result += static_cast<char>(0xE0 | (character >> 12));
            result += static_cast<char>(0x80 | ((character >> 6) & 0x3F));
            result += static_cast<char>(0x80 | (character & 0x3F));
        }
        else if (character <= 0x10FFFF)
        {
            result += static_cast<char>(0xF0 | (character >> 18));
            result += static_cast<char>(0x80 | ((character >> 12) & 0x3F));
            result += static_cast<char>(0x80 | ((character >> 6) & 0x3F));
            result += static_cast<char>(0x80 | (character & 0x3F));
        }
        else
        {
            return "UNKNOWN";
        }

        return result;
    }

    std::string mapVirtualKey(std::uint16_t key)
    {
        switch (key)
        {
        // Controls
        case VK_BACK:
            return "BACKSPACE";
        case VK_TAB:
            return "TAB";
        case VK_CLEAR:
            return "CLEAR";
        case VK_RETURN:
            return "ENTER";
        case VK_PAUSE:
            return "PAUSE";
        case VK_CAPITAL:
            return "CAPS_LOCK";
        case VK_ESCAPE:
            return "ESC";
        case VK_SPACE:
            return "SPACE";

        // Navigation
        case VK_PRIOR:
            return "PAGE_UP";
        case VK_NEXT:
            return "PAGE_DOWN";
        case VK_END:
            return "END";
        case VK_HOME:
            return "HOME";
        case VK_LEFT:
            return "LEFT";
        case VK_UP:
            return "UP";
        case VK_RIGHT:
            return "RIGHT";
        case VK_DOWN:
            return "DOWN";
        case VK_SELECT:
            return "SELECT";
        case VK_PRINT:
            return "PRINT";
        case VK_EXECUTE:
            return "EXECUTE";
        case VK_SNAPSHOT:
            return "PRINT_SCREEN";
        case VK_INSERT:
            return "INSERT";
        case VK_DELETE:
            return "DELETE";
        case VK_HELP:
            return "HELP";

        // Modifiers
        case VK_SHIFT:
            return "SHIFT";
        case VK_LSHIFT:
            return "LEFT_SHIFT";
        case VK_RSHIFT:
            return "RIGHT_SHIFT";
        case VK_CONTROL:
            return "CTRL";
        case VK_LCONTROL:
            return "LEFT_CTRL";
        case VK_RCONTROL:
            return "RIGHT_CTRL";
        case VK_MENU:
            return "ALT";
        case VK_LMENU:
            return "LEFT_ALT";
        case VK_RMENU:
            return "RIGHT_ALT";
        case VK_LWIN:
            return "LEFT_WIN";
        case VK_RWIN:
            return "RIGHT_WIN";
        case VK_APPS:
            return "APPLICATION";
        case VK_SLEEP:
            return "SLEEP";

        // Numeric Keypad
        case VK_NUMLOCK:
            return "NUM_LOCK";
        case VK_SCROLL:
            return "SCROLL_LOCK";
        case VK_NUMPAD0:
            return "NUMPAD_0";
        case VK_NUMPAD1:
            return "NUMPAD_1";
        case VK_NUMPAD2:
            return "NUMPAD_2";
        case VK_NUMPAD3:
            return "NUMPAD_3";
        case VK_NUMPAD4:
            return "NUMPAD_4";
        case VK_NUMPAD5:
            return "NUMPAD_5";
        case VK_NUMPAD6:
            return "NUMPAD_6";
        case VK_NUMPAD7:
            return "NUMPAD_7";
        case VK_NUMPAD8:
            return "NUMPAD_8";
        case VK_NUMPAD9:
            return "NUMPAD_9";
        case VK_MULTIPLY:
            return "NUMPAD_MULTIPLY";
        case VK_ADD:
            return "NUMPAD_ADD";
        case VK_SEPARATOR:
            return "NUMPAD_SEPARATOR";
        case VK_SUBTRACT:
            return "NUMPAD_SUBTRACT";
        case VK_DECIMAL:
            return "NUMPAD_DECIMAL";
        case VK_DIVIDE:
            return "NUMPAD_DIVIDE";

        // Function Keys
        case VK_F1:
            return "F1";
        case VK_F2:
            return "F2";
        case VK_F3:
            return "F3";
        case VK_F4:
            return "F4";
        case VK_F5:
            return "F5";
        case VK_F6:
            return "F6";
        case VK_F7:
            return "F7";
        case VK_F8:
            return "F8";
        case VK_F9:
            return "F9";
        case VK_F10:
            return "F10";
        case VK_F11:
            return "F11";
        case VK_F12:
            return "F12";
        case VK_F13:
            return "F13";
        case VK_F14:
            return "F14";
        case VK_F15:
            return "F15";
        case VK_F16:
            return "F16";
        case VK_F17:
            return "F17";
        case VK_F18:
            return "F18";
        case VK_F19:
            return "F19";
        case VK_F20:
            return "F20";
        case VK_F21:
            return "F21";
        case VK_F22:
            return "F22";
        case VK_F23:
            return "F23";
        case VK_F24:
            return "F24";

        // Browser Keys
        case VK_BROWSER_BACK:
            return "BROWSER_BACK";
        case VK_BROWSER_FORWARD:
            return "BROWSER_FORWARD";
        case VK_BROWSER_REFRESH:
            return "BROWSER_REFRESH";
        case VK_BROWSER_STOP:
            return "BROWSER_STOP";
        case VK_BROWSER_SEARCH:
            return "BROWSER_SEARCH";
        case VK_BROWSER_FAVORITES:
            return "BROWSER_FAVORITES";
        case VK_BROWSER_HOME:
            return "BROWSER_HOME";

        // Volume and Media Keys
        case VK_VOLUME_MUTE:
            return "VOLUME_MUTE";
        case VK_VOLUME_DOWN:
            return "VOLUME_DOWN";
        case VK_VOLUME_UP:
            return "VOLUME_UP";
        case VK_MEDIA_NEXT_TRACK:
            return "MEDIA_NEXT";
        case VK_MEDIA_PREV_TRACK:
            return "MEDIA_PREVIOUS";
        case VK_MEDIA_STOP:
            return "MEDIA_STOP";
        case VK_MEDIA_PLAY_PAUSE:
            return "MEDIA_PLAY_PAUSE";
        case VK_LAUNCH_MAIL:
            return "LAUNCH_MAIL";
        case VK_LAUNCH_MEDIA_SELECT:
            return "LAUNCH_MEDIA";
        case VK_LAUNCH_APP1:
            return "LAUNCH_APP1";
        case VK_LAUNCH_APP2:
            return "LAUNCH_APP2";

        default:
            return "";
        }
    }

    // Mapeia caracteres de dead key (isolados) para nomes legíveis.
    // ABNT2/pt-BR usa: ´ (agudo), ` (grave), ~ (til), ^ (circunflexo), ¨ (trema).
    std::string mapDeadKey(char32_t ch)
    {
        switch (ch)
        {
        case 0x00B4:
            return "ACUTE"; // ´
        case 0x0060:
            return "GRAVE"; // `
        case 0x007E:
            return "TILDE"; // ~
        case 0x005E:
            return "CIRCUMFLEX"; // ^
        case 0x00A8:
            return "DIAERESIS"; // ¨
        case 0x00B8:
            return "CEDILLA"; // ¸
        default:
            return "";
        }
    }
}

std::string KeyboardMapper::toKeyName(const KeyEvent &event)
{
    // 1. Teclas especiais (F1, ENTER, CAPS_LOCK, etc.)
    std::string specialKey = mapVirtualKey(event.virtualKey);
    if (!specialKey.empty())
        return specialKey;

    // 2. Caractere Unicode (letras A-Z, acentos compostos, símbolos)
    if (event.character >= 0x20 &&
        event.character != 0x7F &&
        event.character <= 0x10FFFF)
    {
        // Dead key isolada? (ex.: ´ → ACUTE)
        std::string deadName = mapDeadKey(event.character);
        if (!deadName.empty())
            return deadName;

        // Caractere normal ou composto (ex.: á, A, a, 1, @)
        return unicodeToUtf8(event.character);
    }

    return "UNKNOWN";
}