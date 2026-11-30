# Third-party notices

Syrup is free software under the GNU General Public License v3.0 (see [LICENSE](LICENSE)). It is built with, and includes parts of, the projects below. Each keeps its own license.

| Project | Used for | License |
|---|---|---|
| [libctru](https://github.com/devkitPro/libctru) | 3DS system library; its ndsp audio driver is included in `source/ndsp/`, altered for Syrup (an aux callback in `ndsp.c`) | zlib, see [source/ndsp/LICENSE.libctru](source/ndsp/LICENSE.libctru) |
| [citro3d](https://github.com/devkitPro/citro3d) | GPU drawing | zlib |
| [citro2d](https://github.com/devkitPro/citro2d) | 2D drawing | zlib |
| [devkitARM / newlib](https://devkitpro.org) | Compiler toolchain and C library | GPL toolchain (the compiled program is not covered); newlib: BSD-style licenses |
| [QR Code generator library](https://www.nayuki.io/page/qr-code-generator-library) (Project Nayuki) | The QR codes on screen, in `source/lib/` | MIT, notice kept in [source/lib/qrcodegen.h](source/lib/qrcodegen.h) |
| [Emscripten](https://emscripten.org) | The web version's runtime | MIT / University of Illinois NCSA |

The build also uses [bannertool](https://github.com/Epicpkmn11/bannertool) and [makerom](https://github.com/3DSGuy/Project_CTR) to package the .cia. They are tools only; nothing from them is included in Syrup.

Syrup does not include the console's DSP firmware. It asks you to dump your own (Luma3DS: Miscellaneous options > Dump DSP firmware).
