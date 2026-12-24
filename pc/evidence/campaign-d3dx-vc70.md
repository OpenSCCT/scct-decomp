# Campaign D3DX 9 code built with Visual C++ 7.0

2026-12-24. This note supports `recipe_evidence` for byte-exact Campaign units of the D3DX 9 library, `0x65912e`-`0x6eb990`, that are
recorded with 13.00.9466 and `/O1 /Oi /Gz`. It covers some of them, not the whole library. Addresses are file offsets, which equal RVAs here.

| kind of unit | units (bytes) |
| --- | ---: |
| only 13.00.9466 gives the bytes | 76 (31,836) |
| another compiler gives them too, but the unit lies between two of the first kind in one source file | 40 (5,582) |
| all others, not covered | 233 (39,855) |

Units of the first kind stand close together in five places: `0x65965a`-`0x65b7e3` (textures and surfaces), `0x665920`-`0x66849e` (copies between surfaces), `0x66a454`-`0x66d7cc`
(pixel codecs), `0x66fcc9`-`0x672746` (block codecs, preshader, mapped files) and `0x6c26ca`-`0x6c57c3` (shader compiler and parser). Units of the second kind are at
`0x671944`-`0x671b10` in the preshader and at `0x6c2e67`-`0x6c569e` in the shader parser.

Four units of the first kind (1,266 bytes: `0x6b5213`, `0x6b92a8`, `0x6badea`, `0x6c26ca`) come out right only with `/Ob0`, which turns inlining off. Nothing shows that the original
had this switch. A function that was not visible to the compiler gives the same effect. These four show the compiler and do not cite this note. It covers 72 units (30,570
bytes) of the first kind and 40 (5,582) of the second.

## The compiler

The executable has no Rich header ([campaign-vc6.md](campaign-vc6.md)). The compiler is shown from the code. The toolset is the one of
[versus-vc70-9466.md](versus-vc70-9466.md): `cl.exe` 13.00.9466.0, SHA-256
`05be307f04d8c3a9c211b77e85a63992be4642f14b4de31c04f9bb3d7bb1d65f`.

## Controls

The 349 units (77,273 bytes) recorded with 13.00.9466 were compiled from their own sources by three compilers. 13.00.9466 got the recorded switches. The two others got the
recorded switches and then these in addition, one set at a time:

| compiler | additional switches tried |
| --- | --- |
| VC6 | `/G5`, `/G6`, `/Zp4`, `/Op`, `/Oa`, `/Ob1`, `/Ox`, each of the last four with `/G6`; then `/Ob0`, `/Ob2` alone and with `/G6`, `/G6 /Ob1 /Zp4`, `/G6 /Ow` |
| 13.10.3052 | `/G5`, `/G6`, `/G7`, `/Zp4`, `/Op`, `/Oa`, `/Ob1`, `/Ox`, each of the last four with `/G7`; then `/Ob0`, `/Ob2` alone and with `/G7`, `/G6 /Ob2`, `/G7 /Ow` |

`/Ox` stands for `/Ox /Os` in place of `/O1`. Only the fields that hold an address after linking were masked. Their positions had to agree with
the relocation table of the program. [campaign-d3dx-vc70-controls.tsv](campaign-d3dx-vc70-controls.tsv) has every row.

| units (bytes) | VC6 | 13.10.3052 |
| --- | ---: | ---: |
| gives the bytes with the recorded switches | 75 (4,021) | 216 (38,010) |
| only with additional switches | 140 (23,790) | 1 (278) |
| under no set | 106 (48,315) | 110 (37,977) |
| no result: the source did not compile, or the object lacked the function | 28 (1,147) | 22 (1,008) |

- **`/G6` matters.** Many functions of the shader parser and the shader nodes come out right with VC6 and `/G6`. An earlier form of these controls had only the recorded switches. It
  counted them as evidence for 13.00.9466. They are not.
- VC6 rejected some sources because of the scope of `for` variables. For them it got the switch `/Dfor=if(0);else for`.

The table also lists the 546 units of the library that are recorded with 13.10.3052, tested with the recorded switches alone. 13.00.9466 gives 545 of them.

## Evidence that needs no source

**Equality tests.** For `==` and `!=` of floating point numbers 13.10.3052 writes `fucompp`. VC6 and 13.00.9466 write `fcom`, `fcomp` or
`fcompp`. The test `test ah, 44h` behind the comparison marks these places in retail:

| code | `fucompp` | `fcom`, `fcomp`, `fcompp` |
| --- | ---: | ---: |
| D3DX, `0x65912e`-`0x6eb990` | 0 | 118, in 41 functions |
| `0x64b900`-`0x65912e` | 0 | 18 |
| all other code | 1,444 | 0 |

The 41 functions lie between `0x65ea2f` and `0x6e8665`. None of them comes from the 13.10 code generator known here. They do not tell VC6 from 13.00.
Three places elsewhere look like `fcomp` in a simple count (`0xe11b0`, `0x4189b0`, `0x75c420`). They test the result of an earlier
`fucompp`.

**Filler.** Ten stretches of the library fill their functions with `0x90` up to 16 bytes, as VC6 and 13.00.9466 do for `/O2` code and 13.10
does not ([campaign-vc6.md](campaign-vc6.md)). The longest are `0x6733f0`, `0x67d840`, `0x6a5730` and `0x6acb20`.

## The unit rule

- **Own code.** A unit counts when 13.00.9466 gives its bytes with `/O1 /Oi /Gz`, no other switch that changes code, and neither VC6 nor 13.10.3052 does, with all the switch sets above. That holds for units recorded later too.
- **Between two of them.** A unit that another compiler gives too counts when the nearest units of the first kind on both sides come from its own source file and lie at most
  4,096 bytes apart. A unit with no result does not count.
- All other units stay candidates, also inside the library.

## Switches

The first 246 units of 2026-12-24, with 13.00.9466:

| switches | units identical | bytes identical |
| --- | ---: | ---: |
| `/O1 /Oi /Gz` | 246 of 246 | 54,495 of 54,495 |
| `/O2 /Oi /Gz` | 40 | 671 |
| `/Ox /Os /Oi /Gz` | 239 | 42,704 |
| `/Od /Oi /Gz` | 0 | 0 |
| `/O1 /Gz` | 217 | 41,075 |
| `/O1 /Oi` | 184 | 32,998 |
| `/O1 /Oi /Gz /Oy-` | 136 | 36,317 |
| `/O1 /Oi /Gz /GX` | 200 | 39,022 |
| `/O1 /Oi /Gz /G6` | 246 | 54,495 |

`/O1` is established, `/Oi` by 29 units and `/Gz` by 62. `/GX` is excluded for 46 units. `/G6` changes nothing with 13.00.9466.
The commands of these units say `/O2 /Gy /O1 /Oi /Gz`. The compiler takes the later `/O1` and says so in warning D4025.

## What is not established

- **The build.** The evidence singles out the 13.00 code generator among VC6, 13.00.9466 and 13.10.3052. No other build of 13.00 was
  available. The Rich header of Versus lists other builds of 13.00 beside 9466, among them 9177 and 9178. The units name no `original_compiler`.
- **The whole library.** `crc32` of zlib (`0x680b16`, 245 bytes) is exact with 13.10.3052 and its published source. 13.00.9466 makes 270 bytes from
  it. A reviewer tried twenty variants of the source and found none for 13.00.9466. Either that object has another compiler, or
  the library was built with a compiler between the two. No unit of this note is zlib code.
- **`0x681f44`-`0x6abf10`** has only eleven rebuilt functions and every compiler gives them.
- That no other source or switch set would match with another compiler. The sources were shaped with 13.00.9466.

## Second reviewer

A second reviewer had tables and the program without this text. It rebuilt all rows on which VC6 or 13.10.3052 fail and found no error in the rows of the first kind. Its
verdict: 13.00 is shown for them, as a family and not as build 9466. Attribution by position holds only between two such functions of one source file. The
unit rule follows that.
