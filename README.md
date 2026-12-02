# ChimeraSNES 2

> **Performance, compatibility, accuracy, configurability, fun — choose any 5.**

**ChimeraSNES 2** is a heavily refactored, pure-C Super Nintendo Entertainment System (SNES) libretro core derived from Snes9x. Unlike traditional Snes9x forks that retain the legacy monolithic C++ layout, ChimeraSNES 2 reorganizes the entire codebase into a clean, modular, subsystem-oriented C architecture engineered for maximum performance and cache efficiency on resource-constrained handheld hardware such as the **PlayStation Vita** (ARM Cortex-A9), without sacrificing compatibility or accuracy.

---

## Architecture & Key Features

* **Heavily Refactored Modular C Codebase:**
  * Restructured from Snes9x's legacy C++ source tree into isolated, self-contained hardware modules (`cpu`, `sa1`, `ppu`, `apu`, `dma`, `memory`, `input`, `fx`, `dsp`, `cx4`, `obc1`, `seta`, `spc7110`, `sdd1`, `srtc`, `bsx`, `msu`, `xband`, and `bootleg`).
  * Unified **65c816** instruction core shared between the main CPU and the **SA-1** co-processor, eliminating duplicated opcode tables while keeping hot execution paths compact.
  * Decentralized, per-module serialization (`*/state.c`) replacing the legacy monolithic snapshot reflection tables.
* **Tuned for Low-Power / Handheld CPUs:**
  * SWAR 32-bit/64-bit pixel blending, Mode 7 rendering, and scanline composition paired with branch- and cache-friendly hot loops designed to fit within 32 KB L1 caches.
  * Full support for SNES enhancement chips (including **SA-1**, **SuperFX**, **MSU-1** data & CD-quality audio streaming, **DSP-1/2/3/4**, **CX4**, **S-DD1**, **SPC7110**, **OBC1**, **S-RTC**, **ST-010/ST-011**, and **BS-X**), peripherals (Gamepad, Multitap, Mouse, Super Scope, Justifier, MACS Rifle), and RetroAchievements.
* **User-Editable Game Overrides (`chimerasnes2fixes.ini`):**
  * Externalizes per-game timing, speedhacks, accuracy toggles, and ROM patches into a human-readable INI file matched by **Game ID**, **Internal ROM Name**, or **CRC32** (using O(1) hand-crafted key dispatch) rather than hardcoding workarounds in C.
  * Users, translators, and ROM hack creators can immediately resolve edge-case incompatibilities (such as *Super Mario World* hacks requiring relaxed VRAM/Echo RAM rules or games needing cycle-accurate DSP emulation) without recompiling the core.

---

## Core Options

| Option | Key | Default | Description |
| :--- | :--- | :--- | :--- |
| **Frameskip** | `chisnes2_frameskip` | `Auto` | Skips frames to prevent audio buffer underruns (`Disabled`, `Auto`, `Manual`). |
| **Frameskip Threshold (%)** | `chisnes2_frameskip_threshold` | `33%` | Audio buffer occupancy threshold (`15%`–`60%`) below which frames are dropped in `Manual` mode. |
| **Load the BSX BIOS** | `chisnes2_bsx_bios` | `Skip` | Choose whether to boot directly into BS-X games (`Skip`) or load the BS-X BIOS if present in `system`. |
| **SuperFX Overclock** | `chisnes2_overclock_superfx` | `10 MHz` | Underclock or overclock the SuperFX (GSU) chip (`5 MHz` to `40 MHz`) to improve framerate in SuperFX titles. |
| **Reduce Flickering (Unsafe)** | `chisnes2_reduce_sprite_flicker` | `Disabled` | Raises per-scanline sprite/tile limits to reduce flickering in sprite-heavy games. |
| **Lightgun Crosshairs** | `chisnes2_gun_*` | *(varies)* | Customize crosshair style (17 shapes) and primary/secondary colors (16 colors) independently for Super Scope, Justifier 1, Justifier 2, and MACS Rifle. |

---

## Per-Game Configuration (`chimerasnes2fixes.ini`)

Place `chimerasnes2fixes.ini` either alongside your ROMs (checked first for per-folder overrides) or in your frontend's `assets` directory. Sections are matched in order of specificity (**CRC32** -> **Game ID** -> **ROM Header Name**):

```ini
[SUPER MARIOWORLD]
APUEnableEchoRAMSeparation=1 ; Fix audio on legacy ROM hacks
BlockInvalidVRAMAccess=0     ; Allow mid-frame VRAM writes used by older hacks
ReducedSpriteFlicker=1       ; Raise per-scanline sprite/tile limits
```

### Supported Override Keys

| Key | Description |
| :--- | :--- |
| `APUAccurateDSP=1` | Enables cycle-accurate S-DSP emulation for games that rely on exact DSP timing (e.g., *Clay Fighter 2*, *Street Fighter Alpha 2*, *Clock Tower*). |
| `APUSpeedup=<n>` | Adjusts S-SMP idle-loop speedup behavior (`-1` to disable, `1`–`4` for aggressive skipping). |
| `APUAllowTimeOverflow=1` | Allows S-SMP catch-up time overflow for games sensitive to tight CPU/APU synchronization. |
| `APUDoNotClearCPUIO0=1` | Preserves CPU I/O port 0 state on reset/handshake (used by *PAL Secret of Evermore*). |
| `APUEnableEchoRAMSeparation=1` | Isolates DSP echo buffer writes from main APU RAM for legacy ROM hacks. |
| `BlockInvalidVRAMAccess=0` | Allows VRAM writes outside V-Blank/Forced Blank (fixes graphics in older ROM hacks and *Madden 96*). |
| `ClearIRQActiveOnCLI=1` | Clears pending IRQ state on `CLI` instruction (fixes *Marko's Magic Football*). |
| `HDMATimingOffset=<n>` | Shifts HDMA transfer timing offset in cycles (e.g., `-10` for *Gundam Wing: Endless Duel*). |
| `IRQPendCount=<n>` | Delays IRQ triggering by `<n>` instructions to resolve tight raster IRQ races. |
| `ReducedSpriteFlicker=1` | Increases sprite/tile limits per scanline to reduce flicker in sprite-heavy games. |
| `SA1WaitAddress=<hex>` | Sets the SA-1 idle-loop PC address for automatic wait-loop skipping. |
| `SA1Wait1FillRAM=<hex>` / `SA1Wait2FillRAM=<hex>` | Configures SA-1 I-RAM watch addresses to wake from idle loops. |
| `SA1Wait1SRAM=<hex>` / `SA1Wait2SRAM=<hex>` | Configures SA-1 BW-RAM (SRAM) watch addresses to wake from idle loops. |
| `SRAMInitialValue=<byte>` | Sets initial fill byte (such as `0` or `FF`) for uninitialized cartridge SRAM. |
| `ROMPatch<addr>=<hex>` | Applies an in-memory byte patch at ROM offset `<addr>` on load. |

---

## Building

Examples of builds for some supported platforms (see the Makefile for the full list):

```bash
make platform=vita        # PlayStation Vita (Primary target and weakest supported hardware - ARMv7 Cortex-A9 / NEON)
make platform=r36s        # R36S / Rockchip RK3326 handhelds (64-bit ARMv8 Cortex-A35)
make platform=rpi2        # Raspberry Pi 2 (32-bit ARMv7 Cortex-A7)
make platform=rpi3        # Raspberry Pi 3 (32-bit ARMv8 Cortex-A53)
make platform=rpi3_64     # Raspberry Pi 3 (64-bit AArch64)
make platform=rpi4        # Raspberry Pi 4 (32-bit ARMv8 Cortex-A72)
make platform=rpi4_64     # Raspberry Pi 4 (64-bit AArch64)
make                      # Native Unix / Linux / macOS / Windows (provided you install gmake)
```

---

## Licensing

See [LICENSE.md](LICENSE.md) for full licensing details. Standalone original components by the author are licensed under **0BSD**, audio emulation (`snes_spc`) is licensed under **LGPL-2.1-or-later**, the INI parser (`inih`) is licensed under **BSD-3-Clause**, the libretro API header is licensed under **MIT**, and the combined emulator core is governed by the **Snes9x License**.
