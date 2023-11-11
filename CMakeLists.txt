cmake_minimum_required(VERSION 3.12)
set(CMAKE_C_STANDARD 11)

project(uosnes)
include_directories(platform snes)
add_executable(uosnes platform/config.cpp platform/render.cpp platform/unix.cpp platform/unix_config.cpp platform/uosnes.cpp platform/x11.cpp snes/apu.cpp snes/cheats2.cpp snes/chisnes.cpp snes/controls.cpp snes/cpuexec.cpp snes/dma.cpp snes/dsp3.cpp snes/fxemu.cpp snes/gfx.cpp snes/obc1.cpp snes/sa1.cpp snes/seta010.cpp snes/spc700.cpp snes/srtc.cpp snes/apuexec.cpp snes/cheats.cpp snes/clip.cpp snes/cpu.cpp snes/cpuops.cpp snes/dsp1.cpp snes/dsp4.cpp snes/fxinst.cpp snes/globals.cpp snes/ snes/ppu.cpp snes/sa1cpu.cpp snes/snesapu.cpp snes/spc7110.cpp snes/tile.cpp snes/bsx.cpp snes/chimath.cpp snes/controls2.cpp snes/cpuevent.cpp snes/cx4.cpp snes/dsp2.cpp snes/dsp.cpp snes/getset.cpp snes/memmap.cpp snes/resampler.cpp snes/sdd1.cpp snes/soundux.cpp snes/spc7110dec.cpp snes/xband.cpp)
target_link_libraries(uosnes X11)
