#ifndef UI_LINK_ERROR_HPP
#define UI_LINK_ERROR_HPP

// Which error screen a failed request gets (owner 2026-11-23, item 17; identical rule on the base and the remote).
//  NoLink                      -> ConnLost ("Odpojeno") at once.
//  Timeout (link up, no ACK)   -> ConnLost when a 2nd Timeout follows within WINDOW_MS, or the peer is already known to be
//                                 gone, or the request was a STOP; otherwise NoResponse ("Bez odpovedi / Zkus znovu").
//  Nak                         -> Error ("Chyba" + the reason).
// Pure logic, host-testable.

#include <cstdint>

namespace ui {

    enum class LinkFailure : uint8_t { NoLink, Timeout, Nak };
    enum class LinkVerdict : uint8_t { ConnLost, NoResponse, Error };

    class LinkErrorPolicy {
        public:
            static constexpr uint32_t WINDOW_MS = 10000;

            constexpr LinkVerdict classify(LinkFailure f, bool peerAlive, bool wasStop, uint32_t nowMs) {
                switch (f) {
                    case LinkFailure::NoLink: return LinkVerdict::ConnLost;
                    case LinkFailure::Nak:    return LinkVerdict::Error;
                    case LinkFailure::Timeout: break;
                }
                bool second = _have && static_cast<uint32_t>(nowMs - _lastMs) < WINDOW_MS;
                _have = true;
                _lastMs = nowMs;
                return (second || !peerAlive || wasStop) ? LinkVerdict::ConnLost : LinkVerdict::NoResponse;
            }

            constexpr void reset() { _have = false; }

        private:
            uint32_t _lastMs = 0;
            bool _have = false;
    };

}

#endif
