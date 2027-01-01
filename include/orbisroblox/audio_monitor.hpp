#pragma once
#include <cstdint>

namespace orbisroblox {
// Counts underrun notifications reported by a future audio backend.
class AudioMonitor {
public:
    void reportUnderrun();
    void reportFramesPlayed(std::uint64_t frames);
    std::uint64_t underruns() const;
    std::uint64_t framesPlayed() const;

private:
    std::uint64_t underruns_ = 0;
    std::uint64_t framesPlayed_ = 0;
};
}
