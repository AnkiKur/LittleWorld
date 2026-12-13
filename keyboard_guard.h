#pragma once

class KeyboardGuard {
public:
    explicit KeyboardGuard(void* window);
    ~KeyboardGuard();
    void release();
    KeyboardGuard(const KeyboardGuard&) = delete;
    KeyboardGuard& operator=(const KeyboardGuard&) = delete;
};
