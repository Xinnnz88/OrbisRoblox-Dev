#pragma once
#include <cstdint>
#include <string>

namespace orbisroblox {
struct RuntimeSnapshot {
    std::uint64_t frames = 0;
    std::uint64_t audioUnderruns = 0;
    std::uint64_t crashEvents = 0;
    double averageFrameMs = 0.0;
    double estimatedFps = 0.0;
};

class Telemetry {
public:
    void recordFrame(double frameMs);
    void recordAudioUnderrun();
    void recordCrashEvent();
    RuntimeSnapshot snapshot() const;
    std::string toJson() const;

private:
    std::uint64_t frames_ = 0;
    std::uint64_t audioUnderruns_ = 0;
    std::uint64_t crashEvents_ = 0;
    double totalFrameMs_ = 0.0;
};
}
