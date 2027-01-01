#include "orbisroblox/telemetry.hpp"
#include "orbisroblox/frame_pacing.hpp"
#include "orbisroblox/audio_monitor.hpp"
#undef NDEBUG  // Release builds must still run the asserts
#include <cassert>

int main() {
    orbisroblox::FramePacing p;
    p.addSample(10.0);
    p.addSample(20.0);
    assert(p.sampleCount() == 2);
    assert(p.averageMs() == 15.0);
    assert(p.maxFrameMs() == 20.0);

    orbisroblox::AudioMonitor a;
    a.reportUnderrun();
    a.reportFramesPlayed(128);
    assert(a.underruns() == 1);
    assert(a.framesPlayed() == 128);

    orbisroblox::Telemetry t;
    t.recordFrame(10.0);
    t.recordAudioUnderrun();
    assert(t.snapshot().frames == 1);
    assert(t.snapshot().audioUnderruns == 1);
    return 0;
}
