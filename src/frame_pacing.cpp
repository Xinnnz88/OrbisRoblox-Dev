#include "orbisroblox/frame_pacing.hpp"

namespace orbisroblox {
void FramePacing::addSample(double frameMs) {
    if (frameMs <= 0.0) return;
    ++count_;
    totalMs_ += frameMs;
    if (frameMs > maxMs_) maxMs_ = frameMs;
}
double FramePacing::averageMs() const {
    return count_ ? totalMs_ / static_cast<double>(count_) : 0.0;
}
double FramePacing::estimatedFps() const {
    const double avg = averageMs();
    return avg > 0.0 ? 1000.0 / avg : 0.0;
}
double FramePacing::maxFrameMs() const { return maxMs_; }
std::uint64_t FramePacing::sampleCount() const { return count_; }
}
