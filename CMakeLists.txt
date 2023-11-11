cmake_minimum_required(VERSION 3.12)
set(CMAKE_C_STANDARD 11)

project(uosnes)
include_directories(platform include)
add_executable(uosnes platform/config.c platform/render.c platform/unix.c platform/unix_config.c platform/uosnes.c platform/x11.cpp

snes/apu.c snes/cheats2.c snes/chisnes.c snes/controls.cpp snes/dma.c snes/dsp3.c snes/fxemu.c snes/gfx.c snes/obc1.c snes/sa1.c snes/seta010.c snes/spc700.c snes/srtc.c snes/apuexec.c snes/cheats.c snes/clip.c snes/cpu.c snes/dsp1.c snes/dsp4.c snes/fxinst.c snes/globals.c snes/ snes/ppu.c snes/sa1cpu.c snes/snesapu.c snes/spc7110.c snes/tile.c snes/bsx.c snes/trigtables.c snes/controls2.c snes/cx4.c snes/dsp2.c snes/dsp.c snes/getset.c snes/memmap.c snes/resampler.c snes/sdd1.c snes/soundux.c snes/spc7110dec.c

snes/cpu/exec.c snes/cpu/getset.c snes/cpu/opcodes.c snes/cpu/state.c
snes/sa1/opcodes.c
snes/xband/getset.c)
set_property(TARGET uosnes PROPERTY ENABLE_EXPORTS ON)
target_link_libraries(uosnes X11)
