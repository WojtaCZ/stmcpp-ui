#ifndef UI_AUTO_CLOSE_HPP
#define UI_AUTO_CLOSE_HPP

// Pure timing of a screen that closes after N ms or on any key (TimedSplash). No hardware, host-testable.
// close semantics: the screen closes exactly once, whichever of timeout/key comes first; start() re-arms it.

#include <cstdint>

namespace ui {

    class AutoClose {
        public:
            constexpr AutoClose() = default;

            constexpr void start(uint32_t timeoutMs) { timeoutMs_ = timeoutMs; elapsedMs_ = 0; open_ = true; }
            constexpr void stop() { open_ = false; }

            // True exactly once, in the call that reaches the timeout.
            constexpr bool tick(uint32_t dtMs) {
                if (!open_) return false;
                elapsedMs_ += dtMs;
                if (elapsedMs_ < timeoutMs_) return false;
                open_ = false;
                return true;
            }

            // Any key: true exactly once while armed (the key closes the screen).
            constexpr bool key() {
                if (!open_) return false;
                open_ = false;
                return true;
            }

            constexpr bool active() const { return open_; }
            constexpr uint32_t elapsedMs() const { return elapsedMs_; }

        private:
            uint32_t timeoutMs_ = 0;
            uint32_t elapsedMs_ = 0;
            bool open_ = false;
    };

}

#endif
