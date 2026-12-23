# Versus: the last runs of padding

This note proves the runs that `tools/padding_map.py` marks `routine` and `object`. The rule is in `AGENTS.md`,
"Decision, 2026-12-23: the last padding". All offsets are file offsets of `SCCT_Versus.ex`.

## Filler between the D3DX8 math routines

| run | bytes | what it is | routine before | routine behind |
| --- | ---: | --- | --- | --- |
| `0x2979d9`-`0x297a00` | 39 | 7 bytes of no-operation, 32 of `0xcc` | `0x297890` | `_a_atan` |
| `0x297da2`-`0x297dc0` | 30 | no-operations | `_a_asin` | `_a_log` |
| `0x297ea9`-`0x297ec0` | 23 | no-operations | `_a_log` | `_a_log10` |
| `0x297fe8`-`0x298000` | 24 | no-operations | `_a_fabs` | `_a_ceil` |
| `0x298065`-`0x298080` | 27 | no-operations | `_a_floor` | `_a_frexp` |
| `0x298130`-`0x298140` | 16 | no-operations | `_a_modf` | `_a_fmod` |
| `0x298188`-`0x2981a0` | 24 | no-operations | `_a_fmod` | `_a_cos`, `_a_sincos` |
| `0x29850e`-`0x298520` | 18 | no-operations | `_a_tan` | `_a_pow` |

The routines from `0x297a00` to `0x2986b8` are one object, `math.obj` of `d3dx8.lib`. The library is the copy that
[versus-d3dx8-intel.md](versus-d3dx8-intel.md) names. The object records the source file `..\lib-src\math.asm`. Its code
section has 3,256 bytes. Retail has the same bytes at `0x297a00`, apart from the 552 bytes that the linker fills in.
The object's symbols give the names and the starts in the table. `_a_log` is at `0x3c0` of the section, for example,
which is `0x297dc0` in the file. Every start in the table lies on a 32-byte boundary. The filler comes from the assembler.

The run at `0x2979d9` crosses two objects. The section of `d3dxtrigsse2.obj` that holds the routine at `0x297890` has 336
bytes. It ends at `0x2979e0`, with the 7-byte no-operation inside it. The section of `math.obj` states an alignment of 64
bytes. The next such boundary is `0x297a00`. The linker filled the 32 bytes between them with `0xcc`.

The tool checks the retail bytes too. Each routine before a run ends in `ret`, without a jump past its end. No call, near
jump or address in the image leads into a run. No short jump nearby does.

## Linker fill in front of small objects

| run | bytes | code before | what follows | alignment |
| --- | ---: | --- | --- | ---: |
| `0x22612d`-`0x22612e` | 1 | `inflate_fast`, ends in `ret` | import jump `DirectDrawCreate` | 2 |
| `0x283b15`-`0x283b16` | 1 | `__ftol2`, ends in `ret` | import jump `_CxxThrowException` | 2 |
| `0x2c3522`-`0x2c3524` | 2 | import jump `_finite` | `__EH_prolog` | 4 |
| `0x2c3543`-`0x2c3544` | 1 | `__EH_prolog`, ends in `ret` | import jump `isdigit` | 2 |

**Import jumps.** The linker writes them itself. No object header states their alignment. An experiment shows it.
`LINK.EXE` 7.00.9466 linked one object with a code section of 12 to 19 bytes, aligned to 1 byte, that calls two imported
functions. Behind a section of even length the first jump followed at once. Behind a section of odd length the linker
wrote one `0xcc` first. The second jump always followed the first directly.

**`__EH_prolog`.** `ehprolog.obj` has one code section of 31 bytes with an alignment of 4. That holds for `msvcrt.lib` and
`libc.lib` of Visual C++ 6 SP6 as well as for `libc.lib` and `libcmt.lib` of the Visual C++ Toolkit 2003. Retail has the same
31 bytes. The library of Visual Studio .NET 2002, which this program links, was not at hand.

## Not covered

`0x2c350f`-`0x2c3510` and `0x283c4f`-`0x283c50` are `0xcc` in front of an import jump as well. They end on a 16-byte
boundary. The older rule already lists them.
