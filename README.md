# OrbisRoblox

Independent research project: a future Android x86-64 compatibility runtime for
jailbroken PS4. This repository is a clean-room starter and does not contain
Robdux source code or Roblox binaries.

## Current status: 0.1.0 — portable core scaffold

Included:
- frame-time statistics (measurement only)
- audio underrun counters (backend hook placeholder)
- crash-event telemetry counter (test hook only)
- JSON telemetry output
- native Termux build and self-test

Not implemented yet:
- PS4 ELF/OELF executable entry point
- Orbis system API bindings
- Android Bionic / linker / JNI compatibility
- Android framework services
- Vulkan/OpenGL ES translation
- PS4 audio and controller backends
- Roblox APK loading or execution

## Build on Android / Termux

Install packages:

```sh
pkg update
pkg install clang cmake ninja git
```

Then:

```sh
chmod +x scripts/build-termux.sh
./scripts/build-termux.sh
```

This first build runs on the Android phone as an ARM64 host test. It is NOT a
PS4 executable and does not run Roblox.

## Planned milestones

1. Build and validate this portable core on Termux.
2. Install/prepare OpenOrbis headers, libraries, and target toolchain.
3. Cross-compile a minimal PS4 homebrew executable and test it on the target.
4. Add PS4 logging, memory and controller backends.
5. Research and implement Android native ABI/Bionic/JNI compatibility.
6. Add graphics and audio backends, then profile performance.

## Important architecture note

Android x86-64 native libraries target Android's Bionic libc and Android APIs.
PS4 homebrew targets Orbis OS (FreeBSD-derived). Matching x86-64 CPU architecture
does not make those binaries directly compatible. A substantial compatibility
layer is required; a full Roblox runtime is a long-term research project.

## PS4 build (stage 1, untested on hardware)

Run the "OrbisRoblox PS4 Build" workflow, or `scripts/build-ps4.sh` with
`OO_PS4_TOOLCHAIN` set. Output goes to `dist/`.
