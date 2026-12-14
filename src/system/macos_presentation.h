#pragma once

class MacOSPresentation {
public:
    MacOSPresentation();
    ~MacOSPresentation();
    MacOSPresentation(const MacOSPresentation&) = delete;
    MacOSPresentation& operator=(const MacOSPresentation&) = delete;
    void restore();
private:
    unsigned long previous_ = 0;
    bool active_ = false;
};
