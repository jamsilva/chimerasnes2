# ChimeraSNES 2

> **Performance, compatibility, accuracy, configurability, fun — choose any 5.**

**ChimeraSNES 2** is a heavily refactored, pure-C Super Nintendo Entertainment System (SNES) libretro core engineered for maximum performance and cache efficiency on resource-constrained handheld hardware such as the **PlayStation Vita** (ARM Cortex-A9), without sacrificing compatibility or accuracy. True to its *Chimera* name, it stitches together the strongest subsystems across multiple SNES emulation eras: a modern Snes9x 1.63-era CPU, memory map, timing, and coprocessor core; a 1.52–1.53-era Blargg S-SMP paired with a unique dual-DSP engine (Blargg's rarely used standalone fast DSP alongside `uosnes`'s `snesapu` accurate DSP); and a heavily optimized, pure-C Snes9x 1.43-derived scanline renderer.

---

## Architecture & Key Features

* **Heavily Refactored Modular C Codebase:**
  * Restructured from Snes9x's legacy monolithic C++ source tree into isolated, self-contained hardware modules (`cpu`, `sa1`, `ppu`, `apu`, `dma`, `memory`, `input`, `fx`, `dsp`, `cx4`, `obc1`, `seta`, `spc7110`, `sdd1`, `srtc`, `bsx`, `msu`, `xband`, and `bootleg`).
  * Unified **65c816** instruction core shared between the main CPU and the **SA-1** co-processor's implementations.
  * Decentralized, per-module serialization (`*/state.c`) replacing the legacy monolithic snapshot reflection tables.
* **Hybrid Audio & Video Pipeline:**
  * **Dual-Mode S-DSP & Blargg S-SMP:** Combines Blargg's S-SMP and standalone fast DSP (`sdsp_fast`) for ultra-low CPU overhead with a C port of `uosnes`'s `snesapu` accurate DSP (`sdsp_accurate`), toggled automatically per game via `chimerasnes2fixes.ini` (`APUAccurateDSP=1`).
  * **Cache-Friendly Pure-C Renderer:** Built on a streamlined Snes9x 1.43-derived scanline renderer with optimized pixel blending, Mode 7 rendering, and branch-friendly hot loops tuned to fit within 32 KB L1 caches.
  * Supports frontend-driven frameskip (`RETRO_ENVIRONMENT_GET_AUDIO_VIDEO_ENABLE`), allowing frontends such as **Emu4Vita** and **RetroArch** to manage video frame dropping natively without core-side audio latency overhead.
  * Full support for SNES enhancement chips (including **SA-1**, **SuperFX**, **MSU-1** data & CD-quality audio streaming, **DSP-1/2/3/4**, **CX4**, **S-DD1**, **SPC7110**, **OBC1**, **S-RTC**, **ST-010/ST-011**, **BS-X**, **XBAND**, and bootleg mappers), peripherals (Gamepad, Multitap, Mouse, Super Scope, Justifier, MACS Rifle), and RetroAchievements.
* **User-Editable Game Overrides (`chimerasnes2fixes.ini`):**
  * Externalizes per-game timing, speedhacks, accuracy toggles, and ROM patches into a human-readable INI file matched by **Game ID**, **Internal ROM Name**, or **CRC32** (using O(1) hand-crafted key dispatch) rather than hardcoding workarounds in C.
  * Users, translators, and ROM hack creators can immediately resolve edge-case incompatibilities (such as *Super Mario World* hacks requiring relaxed VRAM/Echo RAM rules or games needing cycle-accurate DSP emulation) without recompiling the core.

---

## Download & Installation (PS Vita)

Pre-compiled standalone VPK builds bundled with **Emu4Vita** are available on the [Emu4Vita Releases](https://github.com/jamsilva/emu4vita/releases) page.

1. Download the latest `ChimeraSNES2.vpk` and transfer it to your PS Vita via VitaShell.
2. Install the VPK and place your SNES ROMs (`.sfc`, `.smc`, `.zip`, `.7z`) anywhere on `ux0:` or `uma0:`.
3. *(Optional)* Place custom [`chimerasnes2fixes.ini`](https://raw.githubusercontent.com/jamsilva/chimerasnes2/refs/heads/master/chimerasnes2fixes.ini) overrides alongside your ROMs or in the app's `assets` or `system` folder.

---

## Core Options

| Option | Key | Default | Description |
| :--- | :--- | :--- | :--- |
| **Frameskip** | `chisnes2_frameskip` | `Manual` | Skips frames to prevent audio buffer underruns (`Disabled`, `Auto`, `Manual`). |
| **Frameskip Threshold (%)** | `chisnes2_frameskip_threshold` | `33%` | Audio buffer occupancy threshold (`15%`–`60%`) below which frames are dropped in `Manual` mode. |
| **Load the BSX BIOS** | `chisnes2_bsx_bios` | `Skip` | Choose whether to boot directly into BS-X games (`Skip`) or load the BS-X BIOS if present in `system`. |
| **SuperFX Overclock** | `chisnes2_overclock_superfx` | `10 MHz` | Adjusts the SuperFX (GSU) chip clock (`5 MHz` to `40 MHz`): **Faster** (underclock) lowers CPU load to improve emulation framerate on handhelds like the PS Vita; **Smoother** (overclock) boosts internal 3D framerates on fast devices. |
| **Reduce Flickering (can break some games)** | `chisnes2_reduce_sprite_flicker` | `Disabled` | Raises per-scanline sprite/tile limits to reduce flickering in sprite-heavy games. |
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
| `APUAccurateDSP=1` | Enables `uosnes`'s `snesapu`-derived S-DSP emulation for games that rely on exact DSP behavior (e.g., *Clay Fighter 2*, *Street Fighter Alpha 2*, *Clock Tower*). |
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
make platform=vita    # PlayStation Vita (Primary target and weakest supported hardware - ARMv7 Cortex-A9 / NEON)
make platform=r36s    # R36S / Rockchip RK3326 handhelds (64-bit ARMv8 Cortex-A35)
make platform=rpi2    # Raspberry Pi 2 (32-bit ARMv7 Cortex-A7)
make platform=rpi3    # Raspberry Pi 3 (32-bit ARMv8 Cortex-A53)
make platform=rpi3_64 # Raspberry Pi 3 (64-bit AArch64)
make platform=rpi4    # Raspberry Pi 4 (32-bit ARMv8 Cortex-A72)
make platform=rpi4_64 # Raspberry Pi 4 (64-bit AArch64)
make                  # Native Unix / Linux / macOS / Windows (provided you install gmake)
```

---

## Licensing

See [LICENSE.md](LICENSE.md) for full licensing details. Standalone original components by the author are licensed under **0BSD**, audio emulation (`snes_spc` / `snesapu`-derived DSP) is licensed under **LGPL-2.1-or-later**, the INI parser (`inih`) is licensed under **BSD-3-Clause**, the libretro API header is licensed under **MIT**, and the combined emulator core is governed by the **Snes9x License**.
