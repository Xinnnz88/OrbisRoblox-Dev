#include "orbisroblox/telemetry.hpp"
#include "orbisroblox/frame_pacing.hpp"
#include "orbisroblox/audio_monitor.hpp"
#include <iostream>

int main() {
    orbisroblox::Telemetry telemetry;
    orbisroblox::FramePacing pacing;
    orbisroblox::AudioMonitor audio;

    // Synthetic samples prove the portable core is wired together.
    // Real PS4 frame/audio measurements will replace these later.
    for (double ms : {16.7, 16.8, 18.2, 33.4, 16.6}) {
        pacing.addSample(ms);
        telemetry.recordFrame(ms);
    }
    audio.reportFramesPlayed(480);
    telemetry.recordAudioUnderrun();
    telemetry.recordCrashEvent(); // test event only; not a real crash

    std::cout << "OrbisRoblox Core " << "0.1.0\n";
    std::cout << "Frame samples: " << pacing.sampleCount() << "\n";
    std::cout << "Average FPS estimate: " << pacing.estimatedFps() << "\n";
    std::cout << "Worst frame (ms): " << pacing.maxFrameMs() << "\n";
    std::cout << "Audio underruns: " << audio.underruns() << "\n";
    std::cout << "Telemetry:\n" << telemetry.toJson();
    return 0;
}
