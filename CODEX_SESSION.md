# Pulp-CLAP Agent Handoff / Codex Session

## Project Overview
`pulp-clap` is a CLAP (Clever Audio Plugin) wrapper for the **Pulp/Skred** synthesizer engine. It embeds the Skred DSP engine as a standalone instrument and effect plugin for modern DAWs like Bitwig and Reaper.

## Architecture & Integration
- **Build System**: Uses CMake. Downloads the Skred engine from GitHub (`FetchContent`) and **statically links** against `libapi.a` so the plugin is fully self-contained. It extracts the auto-generated `SKODE_DOCS.md` into the build directory alongside the compiled `.clap` file.
- **Audio Routing (`CLAP_EXT_AUDIO_PORTS`)**: Implements 1 stereo input and 1 stereo output. The incoming audio buffer is routed to `skred_process_stereo_with_input()`, feeding Skred's live capture waveforms (`w7` and `w8`).
- **MIDI Routing**: Reads `CLAP_EVENT_NOTE_ON` and `CLAP_EVENT_NOTE_OFF` events from the host and dispatches them via the "fast-path" API (`skred_execute_opcode`) directly to Voice 0, bypassing Skred's text parser for zero latency.
- **State Management (`CLAP_EXT_STATE`)**: The DAW can load `.skred` patch configurations, which the plugin passes to `skred_command()` to dynamically configure the engine (oscillators, filters, bitcrushers, etc.) upon initialization.
- **Parameters (`CLAP_EXT_PARAMS`)**: Skeleton implementation exists, but currently only maps parameter IDs directly to `skode_opcode_t` values. (Subject to change in future iterations).

## Test Host (`tests/host.c`)
To avoid requiring a heavy DAW for basic testing, `pulp-clap` includes a real-time standalone test host built with `miniaudio.h`.
- **Duplex Audio**: Grabs the default microphone and speakers. Routes the mic directly into the CLAP plugin for testing live DSP.
- **MIDI Keyboard**: Binds terminal keys `a` through `k` to fire real-time MIDI events into the plugin.
- **Usage**: `./tests/host_test build/pulp-clap.clap test_patch.skred`
- *Note*: Ensure callback functions passed to CLAP interfaces (like `stream_read`) remain in the global scope to avoid GNU nested function trampoline segfaults (`-z noexecstack`).

## Current Status & Next Steps
1. **DAW Validation**: The immediate next step is testing `build/pulp-clap.clap` in **Reaper** and **Bitwig** to ensure audio IO, MIDI processing, and state loading function correctly in real-world environments.
2. **CLAP Automation**: Implement a user-friendly way to map native DAW CLAP automation parameters to specific Skred opcodes or variables (e.g. automating filter cutoff or envelope decay).
3. **Advanced Patching**: Figure out the best architecture for users to load custom waveforms, sequences, and deep Ksynth code into the CLAP plugin via the `.skred` state files.
