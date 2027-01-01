#pragma once

namespace orbisroblox::log {
// Writes to the kernel log (klog) and, if possible, /data/orbisroblox.log.
void init();
void info(const char* fmt, ...) __attribute__((format(printf, 1, 2)));
void shutdown();
}
