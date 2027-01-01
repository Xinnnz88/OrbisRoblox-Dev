#include "log.hpp"

#include <cstdarg>
#include <cstdio>
#include <orbis/libkernel.h>
extern "C" int oo_debug_out(int, const char*) __asm__("sceKernelDebugOutText");

namespace orbisroblox::log {
namespace {
std::FILE* file = nullptr;
}

void init() {
    file = std::fopen("/data/orbisroblox.log", "w");
    info("log started, file=%s", file ? "ok" : "unavailable");
}

// Not thread-safe yet; only the main thread logs at this stage.
void info(const char* fmt, ...) {
    char message[900];
    va_list args;
    va_start(args, fmt);
    std::vsnprintf(message, sizeof(message), fmt, args);
    va_end(args);

    char line[1024];
    std::snprintf(line, sizeof(line), "[OrbisRoblox] %s\n", message);
    oo_debug_out(0, line);
    if (file) {
        std::fputs(line, file);
        std::fflush(file);  // keep the last lines if the app crashes
    }
}

void shutdown() {
    if (file) std::fclose(file);
    file = nullptr;
}
}
