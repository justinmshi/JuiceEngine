#ifdef _WIN32
#include <unordered_map>
#include <windows.h>

#include "WindowsInputHandler.h"
#include "InputKeyCode.h"

bool WindowsInputHandler::getKey(InputKeyCode keyCode) const {
  static std::unordered_map<InputKeyCode, int> keyMap({
    { InputKeyCode::L_MOUSE, VK_LBUTTON },
    { InputKeyCode::R_MOUSE, VK_RBUTTON },
    { InputKeyCode::LEFT, VK_LEFT },
    { InputKeyCode::UP, VK_UP },
    { InputKeyCode::RIGHT, VK_RIGHT },
    { InputKeyCode::DOWN, VK_DOWN },
    { InputKeyCode::SPACE, VK_SPACE },
    { InputKeyCode::L_SHIFT, VK_LSHIFT },
    { InputKeyCode::R_SHIFT, VK_RSHIFT },
    { InputKeyCode::L_CTRL, VK_LCONTROL },
    { InputKeyCode::R_CTRL, VK_RCONTROL },
    { InputKeyCode::L_ALT, VK_LMENU },
    { InputKeyCode::R_ALT, VK_RMENU },
    { InputKeyCode::ESC, VK_ESCAPE },
    { InputKeyCode::A, 'A' },
    { InputKeyCode::B, 'B' },
    { InputKeyCode::C, 'C' },
    { InputKeyCode::D, 'D' },
    { InputKeyCode::E, 'E' },
    { InputKeyCode::F, 'F' },
    { InputKeyCode::G, 'G' },
    { InputKeyCode::H, 'H' },
    { InputKeyCode::I, 'I' },
    { InputKeyCode::J, 'J' },
    { InputKeyCode::K, 'K' },
    { InputKeyCode::L, 'L' },
    { InputKeyCode::M, 'M' },
    { InputKeyCode::N, 'N' },
    { InputKeyCode::O, 'O' },
    { InputKeyCode::P, 'P' },
    { InputKeyCode::Q, 'Q' },
    { InputKeyCode::R, 'R' },
    { InputKeyCode::S, 'S' },
    { InputKeyCode::T, 'T' },
    { InputKeyCode::U, 'U' },
    { InputKeyCode::V, 'V' },
    { InputKeyCode::W, 'W' },
    { InputKeyCode::X, 'X' },
    { InputKeyCode::Y, 'Y' },
    { InputKeyCode::Z, 'Z' },
    { InputKeyCode::BACKTICK, VK_OEM_3 }
    });
  if (!keyMap.contains(keyCode))
    return false;
  return GetAsyncKeyState(keyMap[keyCode]) & 0x8000;
}
#endif
