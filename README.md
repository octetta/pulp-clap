# pulp-clap

`pulp-clap` is a CLAP (Clever Audio Plugin) wrapper for the **Skred** audio engine, built by octetta.

It allows you to run Skred as an instrument plugin inside any modern DAW that supports the CLAP standard (like Bitwig Studio, REAPER, etc.).

## How it works

This project automatically fetches the headless Skred API distribution from the main `pulp` repository during configuration. It then wraps the engine, routes MIDI note events, and pumps audio entirely within the DAW's audio callback thread.

## Building

This project uses CMake, but provides a simple Makefile wrapper for convenience.

You must have a C compiler and CMake installed.

```bash
# Configure and build the plugin
make

# Clean the build directory
make clean
```

The output plugin will be compiled to `build/pulp-clap.clap`.

## Installation

Copy the `build/pulp-clap.clap` file to your system's CLAP plugins folder:

- **Linux:** `~/.clap/` or `/usr/lib/clap/`
- **macOS:** `~/Library/Audio/Plug-Ins/CLAP/` or `/Library/Audio/Plug-Ins/CLAP/`
- **Windows:** `C:\Program Files\Common Files\CLAP\`

## License

MIT License. See the [LICENSE](LICENSE) file for details.
Copyright (c) 2026 octetta / Joseph Ellis Stewart
