#include "orbisroblox/telemetry.hpp"
#include <iomanip>
#include <sstream>

namespace orbisroblox {
void Telemetry::recordFrame(double frameMs) {
    if (frameMs <= 0.0) return;
    ++frames_;
    totalFrameMs_ += frameMs;
}
void Telemetry::recordAudioUnderrun() { ++audioUnderruns_; }
void Telemetry::recordCrashEvent() { ++crashEvents_; }

RuntimeSnapshot Telemetry::snapshot() const {
    RuntimeSnapshot s;
    s.frames = frames_;
    s.audioUnderruns = audioUnderruns_;
    s.crashEvents = crashEvents_;
    if (frames_ != 0) {
        s.averageFrameMs = totalFrameMs_ / static_cast<double>(frames_);
        if (s.averageFrameMs > 0.0) s.estimatedFps = 1000.0 / s.averageFrameMs;
    }
    return s;
}

std::string Telemetry::toJson() const {
    const auto s = snapshot();
    std::ostringstream out;
    out << std::fixed << std::setprecision(2)
        << "{\n"
        << "  \"frames\": " << s.frames << ",\n"
        << "  \"average_frame_ms\": " << s.averageFrameMs << ",\n"
        << "  \"estimated_fps\": " << s.estimatedFps << ",\n"
        << "  \"audio_underruns\": " << s.audioUnderruns << ",\n"
        << "  \"crash_events\": " << s.crashEvents << "\n"
        << "}\n";
    return out.str();
}
}
