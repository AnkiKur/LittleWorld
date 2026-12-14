#import <AppKit/AppKit.h>
#include "system/macos_presentation.h"

MacOSPresentation::MacOSPresentation() {
    previous_ = [NSApp presentationOptions];
    [NSApp setPresentationOptions:NSApplicationPresentationHideDock |
                                  NSApplicationPresentationHideMenuBar];
    active_ = true;
}

MacOSPresentation::~MacOSPresentation() { restore(); }

void MacOSPresentation::restore() {
    if (!active_) return;
    [NSApp setPresentationOptions:static_cast<NSApplicationPresentationOptions>(previous_)];
    active_ = false;
}
