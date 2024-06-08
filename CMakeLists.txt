cmake_minimum_required(VERSION 3.15)
set(CMAKE_C_STANDARD 11)

project(uosnes)

if(NOT CMAKE_BUILD_TYPE)
	set(CMAKE_BUILD_TYPE "Release")
endif ()

if (CMAKE_C_COMPILER_ID MATCHES "MSVC")
	add_compile_options(/W4)

	if (CMAKE_BUILD_TYPE STREQUAL "Release")
		string(APPEND CMAKE_C_FLAGS " /O2")
	elseif (CMAKE_BUILD_TYPE STREQUAL "RelWithDebInfo")
		string(APPEND CMAKE_C_FLAGS " /O2 /Zi")
	elseif (CMAKE_BUILD_TYPE STREQUAL "MinSizeRel")
		string(APPEND CMAKE_C_FLAGS " /Os")
	else ()
		string(APPEND CMAKE_C_FLAGS " /Od /Zi")
	endif ()
else ()
	if (CMAKE_C_COMPILER_ID MATCHES "GNU" OR CMAKE_C_COMPILER_ID MATCHES "Clang")
		add_compile_options(-Wall -Wextra -fvisibility=protected)

		if (CMAKE_BUILD_TYPE STREQUAL "Release")
			string(APPEND CMAKE_C_FLAGS " -Ofast")
		elseif (CMAKE_BUILD_TYPE STREQUAL "RelWithDebInfo")
			string(APPEND CMAKE_C_FLAGS " -Ofast -g")
		elseif (CMAKE_BUILD_TYPE STREQUAL "MinSizeRel")
			if (CMAKE_C_COMPILER_ID MATCHES "Clang")
				string(APPEND CMAKE_C_FLAGS " -Oz")
			else ()
				string(APPEND CMAKE_C_FLAGS " -Os")
			endif ()
		else ()
			string(APPEND CMAKE_C_FLAGS "-Og -g")

			if (CMAKE_BUILD_TYPE STREQUAL "Sanitize")
				add_compile_options(-fsanitize=address,leak,undefined)
				add_link_options(-fsanitize=address,leak,undefined)
			endif ()
		endif ()
	endif ()

	if (CMAKE_C_COMPILER_ID MATCHES "GNU")
		string(APPEND CMAKE_C_FLAGS " -fno-tree-vrp")
	endif ()
endif ()

if (CMAKE_BUILD_TYPE STREQUAL "RelWithDebInfo")
	set(CMAKE_BUILD_TYPE "Release")
elseif (CMAKE_BUILD_TYPE STREQUAL "MinSizeRel")
	set(CMAKE_BUILD_TYPE "Release")
elseif (CMAKE_BUILD_TYPE STREQUAL "Sanitize")
	set(CMAKE_BUILD_TYPE "Debug")
endif ()

if (CMAKE_BUILD_TYPE STREQUAL "Release")
	set(CMAKE_INTERPROCEDURAL_OPTIMIZATION TRUE)
endif ()

include_directories(platform include)
add_executable(uosnes
platform/render.c
platform/unix.c
platform/unix_config.c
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
snes/ppu/event.c
snes/clip.c snes/gfx.c snes/ppu.c snes/tile.c

# APU-related functionality
snes/apu/resampler.c
snes/apuexec.c snes/snesapu.c snes/soundux.c snes/spc700.c

# Controller handling
snes/controls.cpp snes/controls2.c

# BS-X peripheral
snes/bsx.c

# DSP{1,2,3,4} enhancement chips
snes/dsp.c snes/dsp1.c snes/dsp2.c snes/dsp3.c snes/dsp4.c

# SuperFX enhancement chip
snes/fxinst.c snes/fxemu.c

# S-DD1 enhancement chip
snes/sdd1.c

# SPC7110 and S-RTC enhancement chips
snes/spc7110.c snes/spc7110dec.c snes/srtc.c




# CPU
snes/cpu/exec.c snes/cpu/getset.c snes/cpu/opcodes.c snes/cpu/state.c

# CX-4 enhancement chip
snes/cx4/getset.c snes/cx4/state.c

# OBC-1 enhancement chip
snes/obc1/getset.c snes/obc1/state.c

# SA1 enhancement chip
snes/sa1/exec.c snes/sa1/getset.c snes/sa1/memmap.c snes/sa1/opcodes.c snes/sa1/state.c

# SETA ST-010 and ST-011 enhancement chips
snes/seta/st010.c snes/seta/st011.c snes/seta/state.c

# XBAND peripheral
snes/xband/getset.c)
set_property(TARGET uosnes PROPERTY ENABLE_EXPORTS ON)
target_link_libraries(uosnes X11)
