# Architecture notes

## Portable core
No platform APIs are called here. The core is testable on Termux ARM64 and can
later be compiled for the PS4 target.

## Platform backends (future)
- `platform/orbis`: Orbis logging, timing, memory, controller, audio and display.
- `platform/android_compat`: Bionic symbols, linker behavior, JNI and required
  Android native APIs.
- `graphics`: guest graphics API translation and PS4 backend.
- `audio`: guest audio API adaptation and PS4 output backend.

## Measurement rules
- Frame-time values must come from a real presentation/timing source.
- Audio underruns must be reported by the actual audio backend.
- Crash events must be recorded by a real crash handler or watchdog.
- Synthetic values in `src/main.cpp` are test data, not PS4 performance results.
