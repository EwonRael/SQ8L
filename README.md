# SQ8L 64-bit port, deslopified

This is a fork of the [AI-driven 64-bit port of the SQ8L plugin](https://github.com/sq8l-revival/SQ8L). The main difference between this fork and its source is that the UI has been redrawn by a human person instead of AI, but there are also some quality-of-life improvements as well.

SQ8L is an amazing (and free!) software synth VST designed by [Siegfried Kullmann](https://www.kvraudio.com/product/sq8l-sq8x-by-siegfried-kullmann). It was first released around 20 years ago and has not seen any updates since around 2008. It's so old that it's very difficult to get running on modern computers.

AI is very good at reverse engineering and reimplementing software, so some folks have gone ahead and [recreated the plugin using AI to work on modern systems](https://github.com/sq8l-revival/SQ8L). The visual design of the plugin includes a lot of the telltale signs of AI-driven design. This fork keeps the same sound engine and replaces the AI visual design with human-made visual design.

**THIS IS AN UNOFFICIAL PORT.** It is not affiliated with Siegfried Kullmann or with Ensoniq. See the [Rights and credits](#rights-and-credits) section for more info.

<p align="center">
  <img src="docs/images/sq8l-ui-comparison-100.png" alt="The original, AI recreation, and deslopified version cycling at 100%">
</p>

## A faithful one-to-one replacement

This port was designed to be a plug-and-play drop-in replacement for the original. It uses all the same naming conventions and chunk format (i.e., save data) as the original plugin, so projects made in a DAW with the original can have this swapped in seamlessly.

The original plugin binary was decompiled, and the port produced bit-identical audio to the original in our tests. There is no behavior (other than crashing under specific circumstances) that the original plugin does that this one doesn't recreate.

## Installation

Download and unpack the prebuilt archive for your system from the
[Releases](../../releases) page. Copy the plug-in format your 64-bit DAW supports,
then restart the DAW and rescan its plug-ins.

**macOS** (10.15 or later, universal): copy `SQ8L.component` to
`~/Library/Audio/Plug-Ins/Components`, `SQ8L.vst3` to `~/Library/Audio/Plug-Ins/VST3`,
`SQ8L.vst` to `~/Library/Audio/Plug-Ins/VST`, `SQ8L.clap` to `~/Library/Audio/Plug-Ins/CLAP`.
The plug-ins are not notarized by Apple, so macOS blocks them when they come from the
internet: remove the quarantine flag in Terminal, then restart your DAW.

```sh
xattr -dr com.apple.quarantine ~/Library/Audio/Plug-Ins/Components/SQ8L.component ~/Library/Audio/Plug-Ins/VST3/SQ8L.vst3 ~/Library/Audio/Plug-Ins/VST/SQ8L.vst ~/Library/Audio/Plug-Ins/CLAP/SQ8L.clap
```

**Windows** (10/11, 64-bit): copy `SQ8L.dll` (VST2) to your VST plug-in folder,
`SQ8L.vst3` to `C:\Program Files\Common Files\VST3`, `SQ8L.clap` to
`C:\Program Files\Common Files\CLAP`. If the old 32-bit `SQ8L.dll` is in the same folder,
keep a copy of it first: the files have the same name.
The Windows build needs no separate compiler or runtime installer.

**Linux** (x86-64 or ARM64, X11 or XWayland): unpack `SQ8L-Linux-x64.tar.gz` (or `-arm64`)
and copy `SQ8L.so` (VST2) to `~/.vst`, `SQ8L.vst3` to `~/.vst3`, `SQ8L.clap` to `~/.clap`
and `SQ8L.lv2` to `~/.lv2`. Copy bundle directories whole and remove old copies
before replacing them. The builds target Ubuntu 24.04 and compatible distributions.
On a minimal Debian or Ubuntu installation, check for the X11 and OpenGL runtime
packages `libx11-6 libxext6 libxcursor1 libxrandr2 libgl1` and `xwayland` if you use Wayland.

The user library (banks A and B) and the options are stored in
`~/Library/Application Support/SQ8L` (macOS), `%APPDATA%\SQ8L` (Windows) or `~/.config/SQ8L`
(Linux) as
`SQ8L_backup.dat` and `SQ8L.ini`, the same files the original kept in its folder. To use an
existing library, copy your old `SQ8L_backup.dat` there (or load it with *FILE → Load
library*).

The manual of the original (`readme.txt` in the SQ8L 0.91b archive) applies unchanged.

## Differences from the original

Modernizing this plugin also means improving and expanding on the original. There are three broad categories of improvement:

1. Fixing problems or annoyances of the original plugin.

   This is stuff like fixing a division-by-zero bug in the envelope code that caused crashes, or improving the way knob turning works with the mouse.

2. Adding in new features.

   This includes things like MTS-ESP (an alternative tuning system) support or adding tempo sync options to LFOs.

3. Modernizing for today's computers.

   This includes releasing the software as a 64-bit plugin that can run natively on Windows, Mac, and Linux, and **allowing for scaling of the plugin to work on HiDPI displays**.

See [Differences from the original](docs/DIFFERENCES_FROM_THE_ORIGINAL.md) for a more complete list of changes.

## Why it needed deslopping

Modern computers, like those with Apple's Retina displays, often have many more pixels than computers from 20 years ago. Because the original plugin wasn't designed with modern systems in mind, the plugin would either look small or blurry on a high-DPI display. Not good.

To combat this, the reimplementation of the plugin recreated the user interface from scratch to allow for rescaling without losing quality. This recreation of the original user interface was done with AI, and the AI did a rather poor job of capturing the nuances and intent of the original design.

<p align="center">
  <img src="docs/images/sq8l-filter-lines-300.png" alt="The FILTER button and its signal lines in all three versions at 300%">
</p>

*The three lines leading to the FILTER button stop short of the button in the original, but in the AI recreation extend beyond it for some reason?*

<p align="center">
  <img src="docs/images/sq8l-seven-segment-300.png" alt="The red seven-segment display in all three versions at 300%">
</p>

*The diagonal tips of the seven-segment display have been approximated using pill-shaped lines that overlap in ways real seven-segment displays can't.*

<p align="center">
  <img src="docs/images/sq8l-logo-300.png" alt="The SQ8L logo in all three versions at 300%">
</p>

*The diagonal cutout of the Q has been recreated using straight lines.*

The original plugin was clearly designed by a human and included many beautiful nuances that gave it life. Many of these design decisions were so subtle that they were not the sort of thing you would consciously notice, but collectively they gave the plugin a refined feeling.

<p align="center">
  <img src="docs/images/sq8l-knob-comparison-400.png" alt="The same knob turning in sync across all three versions at 400%">
</p>

*The original plugin had ridges on the knobs that were so tiny they were almost impossible to see. Can you see the gear-like ridges on the knob?*

The AI recreation of the plugin misses a lot of the details of the original. It gives it a feeling of a cheap knock-off and does a disservice to the effort and care that went into the original. I have done my best to notice and correct these disparities.

<p align="center">
  <img src="docs/images/sq8l-three-versions-300.png" alt="The original, AI recreation, and deslopified version cycling at 300%">
</p>

<p align="center">
  <img src="docs/images/sq8l-side-by-side-100.png" alt="Two copies of the original, then the AI recreation on the left and the deslopified version on the right, at 100%">
</p>

## Other changes in this fork

- Fixed a scaling issue on some Linux systems
- Added DAW-automatable controls
- Added support for Scala and KBM files

## Building from source

Requirements: CMake ≥ 3.22, Ninja, a C++17 compiler (Clang, GCC or MSVC), Git.

```sh
git clone --recursive <this repository>
cd SQ8L
cmake -S . -B build -G Ninja
cmake --build build
```

- macOS universal: add `-DCMAKE_OSX_ARCHITECTURES="arm64;x86_64" -DCMAKE_OSX_DEPLOYMENT_TARGET=10.15`.
- Linux: install the X11 and OpenGL development packages first (Debian/Ubuntu:
  `libx11-dev libxext-dev libxcursor-dev libxrandr-dev libgl-dev libdbus-1-dev`).
- Windows x64 from macOS/Linux with MinGW-w64:
  `-DCMAKE_TOOLCHAIN_FILE=cmake/mingw-w64-x86_64.cmake` (Linux: use the `-posix` compilers).
- Plug-ins are written to `build/bin/`.

On Windows, build natively with Visual Studio 2022 instead (`cl.exe` or `clang-cl`, both
x64) through the presets in `CMakePresets.json`, which write to `build/<preset>/bin/`:

```sh
cmake --preset msvc        # or: clang-cl, msvc-debug, clang-cl-debug
cmake --build --preset msvc
```

In VS Code, pick the preset in the status bar and press F7; the CMake Tools extension
supplies the x64 developer environment. Run the presets from a Developer Command Prompt
otherwise. Building `third_party/core-math` with `cl.exe` needs `src/compat/core_math_msvc.hpp`,
which supplies the 128-bit integer type and the GCC builtins MSVC lacks.

Check that the engine still reproduces the original (no original files needed):

```sh
cmake --build build --target sq8l_render_check
./build/sq8l_render_check --regression tests/regression
```

This renders 243 MIDI cases and compares a hash of the output with the hash of the original
plugin's output.

## How it was made

- `oracle/` — a small Win32 emulator (Unicorn) that runs the **original** `SQ8L.dll` on any
  platform: it renders audio through the VST2 interface and even opens and drives the
  original editor (USER32/GDI emulated on a framebuffer). It is the reference for all tests.
- `re/scripts/` — analysis tools: Delphi class/RTTI recovery, form (DFM) decoding, Ghidra
  export per Delphi unit, data extraction.
- `tests/` — differential tests: real calls of the original routines are captured in the
  emulator and replayed on the C++ code, which must give identical results and state.
- `docs/` — [porting guide](docs/PORTING_GUIDE.md) (x87 floating point semantics, Delphi
  conventions, method), [GUI architecture](docs/GUI_ARCHITECTURE.md) and one document per
  module of the original (`docs/modules/`).
- `src/engine/` the synth engine, `src/gui/` the editor, `src/plugin/` the plug-in
  (DPF) and platform layers (macOS, Windows).

The emulator and the differential tests need the original plugin, which is **not**
included. Put `SQ8L.dll` (v0.91b, SHA-256
`ffbb70884a6cd2af9600d287deebb2ba8dc6ec2270150ceef04c23d0fc92ab0e`) and `SQ8L.ini` from
the original archive in `original/`, install `requirements.txt`, and run
`tools/prepare_reference.sh`.

## Rights and credits

**SQ8L** © 2006–2008 Siegfried Kullmann. Factory sounds in bank C by Ole Jeppesen and
Siegfried Kullmann; bank D contains the Ensoniq SQ-80 factory sounds. Thanks to Rainer
Buchty "for SQ-80 resources & disassembled OS code", as in the original.

This port reproduces SQ8L's behaviour, artwork and data (including the SQ-80 wave ROM and
factory sounds that the original plugin contained) to preserve a freeware instrument that
could no longer run. It is free, non-commercial and published in good faith. The rights
to the original work belong to Siegfried Kullmann; Ensoniq, ESQ-1 and SQ-80 are
trademarks of their respective owners.

If you hold rights to any part of this work and object to its publication, please
[open an issue](../../issues) (you can ask there for a private contact) and it will be
addressed promptly.

Third-party components and their licences: see [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md).
Licence of this repository: see [LICENSE.md](LICENSE.md).
