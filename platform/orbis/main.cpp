#include "log.hpp"
#include "orbisroblox/telemetry.hpp"

#include <orbis/libkernel.h>

int main() {
    namespace log = orbisroblox::log;
    log::init();
    log::info("stage 1 entry point reached");

    orbisroblox::Telemetry telemetry;
    telemetry.recordFrame(16.7);  // synthetic value, only checks core linkage
    log::info("core linked, frames=%llu",
              static_cast<unsigned long long>(telemetry.snapshot().frames));

    // Homebrew apps should not return from main; close it from the PS menu.
    unsigned long long seconds = 0;
    for (;;) {
        sceKernelUsleep(5 * 1000 * 1000);
        seconds += 5;
        log::info("alive %llu s", seconds);
    }
}
