#include <ui/timed_splash.hpp>

namespace ui {

    void TimedSplash::tickScroll(int elapsedMs) {
        SplashScreen::tickScroll(elapsedMs);
        if (elapsedMs > 0 && timer_.tick(static_cast<uint32_t>(elapsedMs))) close();
    }

    void TimedSplash::close() {
        // Only when this splash really is on top (a push at full depth is ignored, popping then would hit another screen).
        if (nav_.current() == this) {
            if (target_) nav_.reset(target_);
            else nav_.pop();
        }
        if (onClosed_) onClosed_(closedData_);
    }

}
