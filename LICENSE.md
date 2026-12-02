# Licensing Information

**ChimeraSNES 2** is a derivative work of **Snes9x** (incorporating audio emulation from **snes_spc** and the **libretro** API header) and is governed as a whole by the **Snes9x License**.

---

## Original Contributions (BSD Zero Clause License — 0BSD)

The following standalone files were written from scratch by **João Silva** and are licensed under the **BSD Zero Clause License (0BSD)**:

### Headers (`include/`)
* `include/new/bootleg.h`
* `include/new/config.h`
* `include/new/input.h`
* `include/new/ppu.h`
* `include/new/xband.h`
* `include/utils/base.h`
* `include/utils/buffer.h`
* `include/utils/state.h`

### Libretro Frontend (`libretro/`)
* `libretro/libretro.c`
* `libretro/libretro_options.c`
* `libretro/libretro_options.h`
* `libretro/winfopen.i`

### Core Implementation (`snes/`)
* `snes/bootleg/getset.c`
* `snes/bootleg/state.c`
* `snes/cpu/state.c`
* `snes/cx4/state.c`
* `snes/dma/state.c`
* `snes/dsp/state.c`
* `snes/fx/state.c`
* `snes/input/crosshairs.c`
* `snes/input/read.c`
* `snes/memory/config.c`
* `snes/memory/state.c`
* `snes/memory/string.c`
* `snes/obc1/state.c`
* `snes/ppu/state.c`
* `snes/sa1/state.c`
* `snes/seta/state.c`
* `snes/state/state.c`
* `snes/utils/buffer.c`

### BSD Zero Clause License (0BSD)

Copyright (c) **2024-2026** **João Silva**

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.

---

## Third-Party Components

* **APU Emulation (`snes/apu/`):** Derived from `snes_spc` by Shay Green (blargg) — licensed under the **GNU Lesser General Public License v2.1 or later (LGPL-2.1-or-later)**.
* **Libretro API (`libretro/libretro.h`):** Copyright (C) 2010–2023 The RetroArch team — licensed under the **MIT License**.
* **INI Parser (`include/ini.h`, `snes/memory/ini.c`):** Derived from [inih](https://github.com) by Ben Hoyt — licensed under the **BSD 3-Clause License**.

---

## Snes9x License

All remaining files (including headers and source files adapted from Snes9x, uoSnes9x, and ZSNES) and the combined software as a whole are governed by the **Snes9x License**:

> Snes9x - Portable Super Nintendo Entertainment System (TM) emulator.
>
> (c) Copyright 1996 - 2002  Gary Henderson (gary.henderson@ntlworld.com), Jerremy Koot (jkoot@snes9x.com)
>
> (c) Copyright 2002 - 2004  Matthew Kendora
>
> (c) Copyright 2002 - 2005  Peter Bortas (peter@bortas.org)
>
> (c) Copyright 2004 - 2005  Joel Yliluoma (http://iki.fi)
>
> (c) Copyright 2001 - 2006  John Weidman (jweidman@slip.net)
>
> (c) Copyright 2002 - 2006  funkyass (funkyass@spam.shaw.ca), Kris Bleakley (codeviolation@hotmail.com), Brad Jorsch (anomie@users.sourceforge.net), Nach (n-a-c-h@users.sourceforge.net), zones (kasumitokoduck@yahoo.com)
>
> (c) Copyright 2006 - 2007  nitsuja
>
> (c) Copyright 2009 - 2017  BearOso, OV2
>
> Permission to use, copy, modify and/or distribute Snes9x in both binary and source form, for non-commercial purposes, is hereby granted without fee, providing that this license information and copyright notice appear with all copies and any derived work.
>
> This software is provided 'as-is', without any express or implied warranty. In no event shall the authors be held liable for any damages arising from the use of this software.
>
> Snes9x is freeware for PERSONAL USE only. Commercial users must seek permission of the copyright holders first. Commercial use includes, but is not limited to:
> * Charging for Snes9x or Snes9x-based software.
> * Including Snes9x in anything that costs money.
> * Anything which motivates or results in financial gain.
>
> If you are a commercial user and have reached an agreement with the copyright holders to use Snes9x as part of your product, you will also be given the license key/code for commercial use.
>
> The copyright holders reserve the right to refuse, cancel, or revoke this license at any time, for any reason.

---

## INI Parser (`inih` — BSD 3-Clause License)

`include/ini.h` and `snes/memory/ini.c` are derived from [inih](https://github.com) by Ben Hoyt:

> Copyright (c) 2009, Ben Hoyt
> All rights reserved.
>
> Redistribution and use in source and binary forms, with or without modification, are permitted provided that the following conditions are met:
>
> * Redistributions of source code must retain the above copyright notice, this list of conditions and the following disclaimer.
> * Redistributions in binary form must reproduce the above copyright notice, this list of conditions and the following disclaimer in the documentation and/or other materials provided with the distribution.
> * Neither the name of Ben Hoyt nor the names of its contributors may be used to endorse or promote products derived from this software without specific prior written permission.
>
> THIS SOFTWARE IS PROVIDED BY BEN HOYT ''AS IS'' AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL BEN HOYT BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.

