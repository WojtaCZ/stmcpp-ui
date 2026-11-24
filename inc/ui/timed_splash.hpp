#ifndef UI_TIMED_SPLASH_HPP
#define UI_TIMED_SPLASH_HPP

#include "splash_screen.hpp"
#include "navigator.hpp"
#include "auto_close.hpp"

namespace ui {

    // A splash that closes by itself after timeoutMs or on ANY key (the key is consumed), then
    //  - pops itself (target == nullptr), or
    //  - resets the navigator to `target` (e.g. the main menu).
    // Driven by tickScroll(), so the owner must call Navigator::tickScroll() with the real elapsed time.
    class TimedSplash : public SplashScreen {
        public:
            using ClosedCallback = void (*)(void* userData);

            TimedSplash(Navigator& nav, Screen* target, uint32_t timeoutMs,
                        const char* title, const char* subtitle = "", const char* comment = "")
                : SplashScreen(title, subtitle, comment), nav_(nav), target_(target), timeoutMs_(timeoutMs) {}

            void setTarget(Screen* target) { target_ = target; }
            void setOnClosed(ClosedCallback cb, void* userData = nullptr) { onClosed_ = cb; closedData_ = userData; }

            // Re-arm the timer, e.g. after the text changed while the splash is already on top.
            void restart() { timer_.start(timeoutMs_); markDirty(); }

            bool handleInput(InputEvent) override { if (timer_.key()) close(); return true; }
            void onEnter() override { timer_.start(timeoutMs_); }
            void onExit() override { timer_.stop(); }
            void tickScroll(int elapsedMs) override;

        private:
            void close();

            Navigator& nav_;
            Screen* target_;
            uint32_t timeoutMs_;
            AutoClose timer_;
            ClosedCallback onClosed_ = nullptr;
            void* closedData_ = nullptr;
    };

}

#endif
