#include "keyboard_guard.h"

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <array>

namespace {
HWND gameWindow = nullptr;
HHOOK keyboardHook = nullptr;
std::array<bool, 256> suppressed{};

LRESULT CALLBACK filterKeyboard(int code, WPARAM message, LPARAM data) {
    if (code == HC_ACTION) {
        const auto& key = *reinterpret_cast<const KBDLLHOOKSTRUCT*>(data);
        const DWORD vk = key.vkCode;
        const bool down = message == WM_KEYDOWN || message == WM_SYSKEYDOWN;
        const bool up = message == WM_KEYUP || message == WM_SYSKEYUP;
        if (up && vk < suppressed.size() && suppressed[vk]) {
            suppressed[vk] = false;
            return 1;
        }
        if (down && GetForegroundWindow() == gameWindow) {
            const bool alt = (key.flags & LLKHF_ALTDOWN) != 0;
            const bool ctrl = (GetAsyncKeyState(VK_CONTROL) & 0x8000) != 0;
            const bool block = vk == VK_LWIN || vk == VK_RWIN || vk == VK_F23 ||
                (alt && (vk == VK_TAB || vk == VK_ESCAPE || vk == VK_F4 || vk == VK_SPACE)) ||
                (ctrl && vk == VK_ESCAPE);
            if (block) {
                if (vk < suppressed.size()) suppressed[vk] = true;
                return 1;
            }
        }
    }
    return CallNextHookEx(nullptr, code, message, data);
}
}

KeyboardGuard::KeyboardGuard(void* window) {
    gameWindow = static_cast<HWND>(window);
    keyboardHook = SetWindowsHookExW(WH_KEYBOARD_LL, filterKeyboard, GetModuleHandleW(nullptr), 0);
}

void KeyboardGuard::release() {
    if (keyboardHook) UnhookWindowsHookEx(keyboardHook);
    keyboardHook = nullptr;
    gameWindow = nullptr;
    suppressed.fill(false);
}
#else
KeyboardGuard::KeyboardGuard(void*) {}
void KeyboardGuard::release() {}
#endif

KeyboardGuard::~KeyboardGuard() { release(); }
