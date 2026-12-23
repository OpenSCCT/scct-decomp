# Versus D3DX8 functions built with Intel C++

`pc/library_maps/steam-252084-versus.tsv` lists 48 functions, 10,014 bytes, that the Versus total leaves out by the
project owner's decision (`AGENTS.md`, "Ruling, 2026-12-23"). This note records what they are.

## Where they come from

The game links Microsoft's static library `d3dx8.lib`. The DirectX 8.1 SDK holds a release of it. The copy used here
came out of Microsoft's own installer `dx81sdk_full.exe`, whose Authenticode signature is valid.

| file | SHA-256 |
| --- | --- |
| `dx81sdk_full.exe` | `73f6791e0ae7f8a1d74f71d8ebe517a79c0cbf03fd344424696fd7a3816d2d02` |
| `DXF/DXSDK/lib/d3dx8.lib` | `39a8e21889a7c1f0b966f04a9e7d392de14ddebb3e091dfa1e5ce3e19564fc28` |

47 of the 48 functions are identical to a code section of that library in every byte that the linker does not fill in.
To repeat the comparison, with the library under `local/`:

```sh
cc -std=c99 -O2 -Wall -Wextra -o local/bin/libsections tools/evidence/libsections.c
local/bin/libsections d3dx8.lib SCCT_Versus.ex pc/library_maps/steam-252084-versus.tsv 1
```

The final `1` is the number of rows that rest on other evidence.

That one is `MatrixMultiplyTranspose` for SSE and SSE2 at `0x28fd20`. It has the size of the library's version, 352
bytes, and 173 of them differ. It lies between two sections of the same object that are identical. Both processor table
installers (`0x28d4f0` and `0x28d610`) store its address at offset `0x10` of the table, the slot that the library's own
installers fill with `MatrixMultiplyTranspose`. Retail's installers also fill more slots than those of the 8.1 release
([processor tables](versus-d3dx8-cpu-tables.md)). Retail therefore links another build of the library, probably a newer one.

Several SSE functions have a twin with the same bytes in the SSE2 object. The library's data references tell most twins
apart. The linker merged some of them, and such a row names one of the two objects.

The sizes are those of the library's sections. In 45 rows a section ends with filler that Intel's compiler wrote, 432
bytes in all.

## Which compiler built them

The image keeps two producer records for each of these source files, in the header area from `0x307` to `0x372b`. The
library's objects carry the same records.

| record | source files |
| --- | --- |
| Intel C/C++ Compiler Version 4.5 00015 | `ssefasttable.cpp`, `d3dxmathsse.cpp`, `d3dxquatsse.cpp`, `d3dxtrigsse.cpp` |
| Intel C/C++ Compiler Special Edition W2.0 000316 | `ssefasttable2.cpp`, `d3dxmathsse2.cpp`, `d3dxquatsse2.cpp`, `d3dxtrigsse2.cpp` |

Three functions are known to be an assembly block in a C++ shell: `0x28ded0`, `0x28df10` and `0x296db0`. About a dozen
more look like it. Their shell is Intel's: written as C++, the first two come out two bytes short with Microsoft's
13.00, 13.10 and 6.0 compilers. The other functions were not all tried with a Microsoft compiler. That they need Intel's
is a conclusion from the producer records.

The two processor table installers from `ssefasttable.cpp` and `ssefasttable2.cpp` are not on the list. The recorded
Microsoft compiler builds the same bytes for them, and they count.

No clean copy of either Intel compiler was found. The one copy of 4.5 that turned up sits on a pirated disc and was not
used. No copy of the Special Edition turned up at all. If a clean copy appears, the functions can be rebuilt, and each
counted unit takes its bytes back into the total.

## What stays in the total

Every other compiled function of the library stays in the total. That includes the x87 and 3DNow! functions that wrap
an assembly block in C++ and that a Microsoft compiler built. The library's pure assembly routines are outside the total
under a ruling of their own ([assembly map](../assembly_maps/steam-252084-versus.tsv)): 72 of the 85 routines on that map
lie in the library's address range.
