#include "orbisroblox/audio_monitor.hpp"

namespace orbisroblox {
void AudioMonitor::reportUnderrun() { ++underruns_; }
void AudioMonitor::reportFramesPlayed(std::uint64_t frames) { framesPlayed_ += frames; }
std::uint64_t AudioMonitor::underruns() const { return underruns_; }
std::uint64_t AudioMonitor::framesPlayed() const { return framesPlayed_; }
}
