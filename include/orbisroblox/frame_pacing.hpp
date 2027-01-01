#pragma once
#include <cstdint>

namespace orbisroblox {
// First-pass measurement only; this does not control the PS4 display or GPU.
class FramePacing {
public:
    void addSample(double frameMs);
    double averageMs() const;
    double estimatedFps() const;
    double maxFrameMs() const;
    std::uint64_t sampleCount() const;

private:
    std::uint64_t count_ = 0;
    double totalMs_ = 0.0;
    double maxMs_ = 0.0;
};
}
