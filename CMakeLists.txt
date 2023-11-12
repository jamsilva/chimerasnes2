cmake_minimum_required(VERSION 3.12)
set(CMAKE_C_STANDARD 11)

project(uosnes)
include_directories(platform include)
add_executable(uosnes
platform/config.c
platform/render.c
platform/unix.c
platform/unix_config.c
platform/uosnes.c
platform/x11.cpp

snes/apu.c
snes/cheats2.c
snes/chisnes.c
snes/cheats.c
snes/cpu.c
snes/globals.c
snes/getset.c
snes/memmap.c
snes/trigtables.c
snes/dma.c

# PPU-related functionality
snes/clip.c snes/gfx.c snes/ppu.c snes/tile.c

# APU-related functionality
snes/apuexec.c snes/resampler.c snes/snesapu.c snes/soundux.c snes/spc700.c

# Controller handling
snes/controls.cpp snes/controls2.c

# BS-X peripheral
snes/bsx.c

# CX-4 enhancement chip
snes/cx4.c

# DSP{1,2,3,4} enhancement chips
snes/dsp.c snes/dsp1.c snes/dsp2.c snes/dsp3.c snes/dsp4.c

# SuperFX enhancement chip
snes/fxinst.c snes/fxemu.c

# OBC-1 enhancement chip
snes/obc1.c

# S-DD1 enhancement chip
snes/sdd1.c

# SETA ST-010 enhancement chip
snes/seta010.c

# SPC7110 and S-RTC enhancement chips
snes/spc7110.c snes/spc7110dec.c snes/srtc.c




# CPU
snes/cpu/exec.c snes/cpu/getset.c snes/cpu/opcodes.c snes/cpu/state.c

# SA1 enhancement chip
snes/sa1/exec.c snes/sa1/getset.c snes/sa1/memmap.c snes/sa1/opcodes.c snes/sa1/state.c

# XBAND peripheral
snes/xband/getset.c)
set_property(TARGET uosnes PROPERTY ENABLE_EXPORTS ON)
target_link_libraries(uosnes X11)
