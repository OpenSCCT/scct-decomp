# Versus code built with Visual C++ 5

2026-12-23. This note supports `recipe_evidence` for the byte-exact Versus units of one small library: the
server reporting code for The All-Seeing Eye, at `0x2b9a80`-`0x2ba870`. Addresses are file offsets, which equal
RVAs in this program.

| range | code | verdict |
| --- | ---: | --- |
| `0x2b9a80`-`0x2ba866` | 3,538 bytes in seven functions | exact from one source file with Visual C++ 5 and `/O2 /G6` |
| `0x2ba870` onward | | not this library: the VC6 code of [versus-vc6-9044.md](versus-vc6-9044.md) |

The third block of [versus-vc6-9044.md](versus-vc6-9044.md) starts at `0x2b9a80`. For the range of this note, this note
replaces it. That file is left as it was, because the receipts of the units that cite it bind its hash.

## The compiler

The passes are those of Visual Studio 97 Service Pack 3, unmodified:

| file | version | SHA-256 |
| --- | --- | --- |
| `c1xx.dll` | 11.00.7303 | `e27df3bb9a37058c85dad3fb7d1ed30b9e52d38fb6c0f66c8fdba0a11111d3d9` |
| `c2.exe` | 11.00.7303 | `e75aecaf4073b0817ffb638cae5fff636b2e2d1a090daabf8f68dbc954515fae` |
| `mspdb50.dll` | 5.00.7113 | `730497a2cc447ad0ea91c52ed9aa1b9d21572f4ca37ce686937946c5a98f7f8c` |

The service pack has no `cl.exe`. The unmodified VC6 `cl.exe` starts the passes instead. [TOOLCHAIN.md](../TOOLCHAIN.md)
describes the folder and how the byte gate identifies it.

## Exact functions

One source file, `src/versus/ubi/ase_server.cpp`, compiled by every compiler with `/O2 /G6 /Gy`. An entry is the number
of bytes that differ from retail. Bytes that hold a relocated address are left out of this count. The byte gate checks
those for Visual C++ 5.

| function | size | relocated | VC5 | VC6, plain back end | VC6, Processor Pack | 13.00.9466 | 13.10.3052 |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| `0x2b9a80` AseStop | 31 | 16 | 0 | 0 | 0 | 0 | 0 |
| `0x2b9aa0` AseStart | 889 | 284 | 0 | 261 | 405 | 606 | 616 |
| `0x2b9e20` AseStart, short form | 32 | 4 | 0 | 0 | 0 | 0 | 0 |
| `0x2b9e40` AseWriteServer | 633 | 12 | 0 | 65 | 536 | 607 | 607 |
| `0x2ba0c0` AseWriteRule | 112 | 12 | 0 | 4 | 33 | 33 | 33 |
| `0x2ba130` AseWritePlayer | 379 | 12 | 0 | 347 | 355 | 356 | 356 |
| `0x2ba2b0` AseUpdate | 1,462 | 344 | 0 | 1,075 | 1,085 | 1,054 | 1,057 |

- **The back end decides.** The VC5 front end with the plain VC6 back end gives exactly the numbers of the plain
  VC6 column.
- **The two short functions are no evidence.** Every compiler here reproduces them. They are recorded with Visual
  C++ 5 because they lie directly before and between the others, share their data and come from the same file.
- **AseWriteRule is the clearest case.** The four bytes VC6 gets wrong are the order in which `edi` and `esi` are
  saved and restored.

## Controls

The 127 units at `0x2ba870`-`0x2c34d0` that are recorded with VC6 (33,193 bytes) were compiled from their committed
sources with their recorded switches. [versus-vc5-controls.tsv](versus-vc5-controls.tsv) has every row.

| Visual C++ 5 | units | bytes |
| --- | ---: | ---: |
| differs from retail | 69 | 18,532 |
| also equals retail | 19 | 1,178 |
| not compared: it rejects the source, or its object lacks the function | 39 | 13,483 |

- The first 16 of them, `0x2ba870`-`0x2bbb2b` (4,511 bytes), all differ with Visual C++ 5 and all equal retail with
  their recorded toolset. That puts the end of the VC5 code before `0x2ba870`.
- No unit equals retail with Visual C++ 5 and differs with its recorded toolset. Two units (`0x2bbb30` and
  `0x2bd300`) differ with their recorded toolset here, because this comparison does not model a switch table behind
  the code. The byte gate does, and they pass it. Visual C++ 5 rejects their source.
- The code before `0x2b9a80` was not compared.

## Switches

| switches | Visual C++ 5 |
| --- | --- |
| `/O2 /G6` or `/Ox /G6`, with or without `/Gy` | all seven exact |
| `/O2 /G6` with `/GX`, `/MT`, `/Zi`, `/Op` or `/Ob2` | all seven exact |
| `/O2` without a processor switch, or with `/G3`, `/G4`, `/G5` or `/GB` | the five long functions differ (442, 76, 32, 15 and 782 bytes) |
| `/O1` or `/Od` with `/G6` | all seven differ |
| `/O2 /G6 /Oy-` | all but AseStop differ |
| `/O2 /G6 /Ob0` | AseStart, AseWriteServer and AseUpdate differ |
| `/O2 /G6` with `/Oa` or `/Ow` | AseWriteServer, AseWritePlayer and AseUpdate differ |
| `/O2 /G6` with `/MD` | AseStart differs |
| `/O2 /G6` with `/Oi-` | AseStart and AseUpdate differ |

`/G6` is established for this compiler and source.

## What is not established

- **The service pack.** Only the passes of Service Pack 3 were available. The first release and the other service
  packs may give the same code, so the units name no `original_compiler`.
- **The driver.** The original `cl.exe` was not used. The arguments the VC6 one gives the passes are assumed to be
  equivalent.
- **The switches beside `/G6`.** `/O2` cannot be told from `/Ox`. The table shows which others change nothing.
- **That VC6 could not do it.** The controls hold the source fixed, and that source was shaped with Visual C++ 5.
  Nothing here proves that no other source would match with VC6.
- **The build record.** The Rich header lists 9 objects without a compiler stamp. Visual C++ 5 writes no stamp, so
  that fits. It does not name Visual C++ 5.
- **The language and the names.** The source is C++. That the original was is likely, not shown. Every name in
  the source is invented.
- **The order in the file.** The code of two functions depends on what else is in the file. AseWriteServer differs in
  3 or 4 bytes when AseStart and everything after AseWriteServer are left out. AseUpdate differs in 3 bytes without
  AseStart and AseWriteServer, and in 499 without all the functions before it. The units are therefore built from the
  whole file.
