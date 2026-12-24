# Campaign code built with Visual C++ 6

2026-12-24. This note supports `recipe_evidence` for byte-exact Campaign units of the ubi.com online library that are recorded with VC6, and
for the unwind sections of these functions. Addresses are file offsets. They equal RVAs in this program.

| stretch | what it holds | units (bytes) | only VC6 gives the bytes | first and last such function | largest gap |
| --- | --- | ---: | ---: | --- | ---: |
| `0x5e83a0`-`0x5eb4ee` | chat | 92 (11,413) | 23 (4,639) | `0x5e83a0`, `0x5eb3e0` | 2,473 |
| `0x5eb7c0`-`0x5ed14c` | cryptography | 40 (4,713) | 23 (4,005) | `0x5eb7c0`, `0x5ed010` | 568 |
| `0x5ee180`-`0x5fc46f` | cryptography, protocols, sockets | 274 (51,059) | 107 (29,291) | `0x5ee180`, `0x5fc360` | 8,319 |
| `0x5fceb0`-`0x62faf1` | connections and client | 1,399 (182,707) | 544 (150,261) | `0x5fceb0`, `0x62f910` | 3,600 |
| `0x71efd0`-`0x722e7d` | requests and CD key messages | 96 (14,058) | 52 (11,083) | `0x71efd0`, `0x722e30` | 938 |
| `0x724000`-`0x739455` | results, sessions, packets | 377 (72,409) | 167 (58,459) | `0x724000`, `0x739350` | 2,777 |
| all | | 2,278 (336,359) | 916 (257,738) | | |

The counts are those of 2026-12-24. A unit recorded later cites this note under the same conditions: it lies in one of the stretches, it is
recorded with the VC6 toolset below and the byte gate passes it.

## No build record

The Campaign executable names no compiler. The bytes between the DOS header and the PE header are all zero. The words `Rich`
and `DanS` do not occur there. The linker version is 7.10. The compiler is therefore shown from the code.

## The compiler

| file | SHA-256 |
| --- | --- |
| `cl.exe` | `1bf99f206271ecdbd13da2829192ea2c02e2a44c740b8d72935d5d9cb753b156` |
| `c1.dll` | `fc6771ed73524417877f1263604bf8b9b9cd403c8cfb72b2e25737bdc81d592e` |
| `c1xx.dll` | `ab4610ad56f7278a9c89d055e4189bd8037c7340a21bac5434fe24c7d5a7526d` |
| `c2.dll`, Processor Pack | `6c8e3988a5ccd69a9f9829b5c7512848d71c018b8d24be3928d7b00b5f79f231` |

This is the toolset of [versus-vc6-9044.md](versus-vc6-9044.md). It stamps its C++ objects with product `0x0031`, build 9044.

## Controls

Every VC6 unit was compiled from its own source by VC6 and by three other compilers. VC6 got the recorded switches and gave the bytes of every unit.
The others got the recorded switches and then these in addition:

| compiler | additional switches tried, one set at a time |
| --- | --- |
| 13.00.9466 | `/G5`, `/G6`, `/G7`, `/Zp4`, `/G5 /Zp4`, `/Op`, `/Oa`, `/Ob1`, `/Ox`, each of the last four with `/G5`; then `/Ob0`, `/Ob2`, `/Ow`, alone and with `/G5`, and `/G5 /Ob1 /Zp4` |
| 13.10.3052 | `/G5`, `/G6`, `/G7`, `/Zp4`, `/Ox` |
| VC6 with its plain back end (`5649bd68...`) | `/G5`, `/G6` |

The function's code was compared with retail. Only the fields that hold an address after linking were masked. Their positions had to
agree with the relocation table of the program. [campaign-vc6-controls.tsv](campaign-vc6-controls.tsv) has every row, with the first switch
set that worked.

| the 2,278 units in the stretches | units (bytes) |
| --- | ---: |
| 13.00.9466 gives the bytes under no set | 916 (257,738) |
| 13.00.9466 gives them with the recorded switches | 683 (16,149) |
| 13.00.9466 gives them only with additional switches | 675 (62,421) |
| no result | 4 (51) |
| of the first line: the plain back end does not give them either | 629 (198,152) |

- **The additional switches matter.** 13.00.9466 gives 675 units only with one of them, 480 of these with `/G5`. An earlier form of
  these controls had only the recorded switches. It counted those units as evidence for VC6. They are not.
- 13.10.3052 needed `typename` before dependent types in two headers. It compiled them from an adjusted copy.
- "No result" means that a compiler rejected the source or that its object lacked the function.

The reverse control compiled the 239 units in the stretches that are recorded with 13.10.3052 (5,364 bytes). VC6 gave the bytes of 232
(4,930). The other seven, and five more between the stretches, are one 62-byte function that builds an empty tree, written in C (`tree_head_construction.c`). The second reviewer
built the constructor of the STLport tree in C++ with VC6 and got the bytes of ten of the twelve. 13.10.3052 made 53 bytes from it. The units name the wrong compiler.

## Evidence that needs no source

**Filler.** VC6 and 13.00.9466 fill each `/O2` function up to 16 bytes with `0x90` in the object itself. 13.10.3052 does not.
The 7.10 linker then writes `0xcc`. In the stretches the filler is `0x90` behind 2,619 functions. It is `0xcc` behind one, a jump thunk
at `0x601d30`, and VC6 leaves such thunks without filler. The code that comes from 13.10 has `0xcc`. This excludes 13.10. It does not tell VC6 from 13.00.

**Versus.** 758 of the 916 functions that only VC6 gives (205,772 bytes) have the same bytes in Versus, addresses masked. 637 of these have a
single place there. All of these lie in the first and third block of [versus-vc6-9044.md](versus-vc6-9044.md), in long runs in the same order.
Both programs linked the same library. The Rich header of Versus lists 71 objects of product `0x0031`, build 9044. It lists many objects of 13.00 and one of build 8799 as well.
This supports the attribution. It does not prove it.
The chat part has no counterpart of 32 bytes or more in Versus. It rests on the controls and the filler alone.

## The unit rule

- **In a stretch.** A stretch begins and ends with a function that only VC6 gives. A gap of more than 2,048 bytes between two such functions ends it, unless one source file
  has such functions on both sides of the gap, within 16,384 bytes. Four gaps are crossed that way: `0x5e9507` (`irc_library.cpp`), `0x5ef741` (`digests.cpp`),
  `0x5ffbe0` (`client_messages.cpp`) and `0x734107` (`sr_protocol_states.cpp`). The filler is the same throughout. No function needs another compiler. A unit in a stretch is therefore
  attributed to VC6, also where a newer compiler gives the same bytes.
- **The SHA-1 transform** `0x5efab0` (7,436 bytes) fills most of the gap at `0x5ef741`. 13.00.9466 gives its bytes with `/G5`. It counts by its place in `digests.cpp`, whose next functions
  `0x5f17c0` and `0x5f1800` only VC6 gives. [versus-vc6-9044.md](versus-vc6-9044.md) takes the same bytes as a sign of a VC7.0 object. With the present source VC6 gives them, so that conclusion does not follow.
- **Outside the stretches** a unit does not cite this note.
- **Unwind sections.** The section counts with its function. The compiler writes both in one run. For each section the function
  pushes one address in it. That address holds the frame handler stub. The `FuncInfo` that the stub loads has the magic number
  `0x19930520`. All its clean-up code lies in the section. A section whose function is not recorded does not count.

## Switches

The 1,834 VC6 units that existed on the morning of 2026-12-24, rebuilt with VC6:

| switches | units identical | bytes identical |
| --- | ---: | ---: |
| as recorded | 1,834 of 1,834 | 298,799 of 298,799 |
| `/Ox` for `/O2` | 1,831 | 296,919 |
| `/O1` for `/O2` | 293 | 3,897 |
| `/Od` for `/O2` | 0 | 0 |
| with `/Oy-` | 304 | 15,975 |
| with `/G5` | 1,834 | 298,799 |
| with `/G6` | 616 | 16,284 |
| without `/GX`, 1,626 units that have it | 1,034 | 116,772 |
| without `/Gz`, 1,240 units that have it | 1,168 | 203,078 |

`/O2` is established. `/G6` is excluded for the 1,218 units that differ with it. `/GX` and `/Gz` are established for the units that need
them (450 and 72 differ without). For the others they are taken from the source file they share. `/G5` changes nothing with VC6 and `/Zp4` was not tested.
`/Yc` and `/Fp` make a precompiled header. They are no claim about the original.

## What is not established

- That VC6 built a particular function of a stretch when the table says that a newer compiler gives it too.
- That no other source or switch set would match with a newer compiler. Most sources were shaped with VC6. The controls hold the source fixed.
- **The exact build.** The evidence singles out the VC6 toolset above among the four compilers tried. Back ends near build 9044 were not available. Build 9044 is shown for
  629 functions, not for every object. The plain back end gives the MD5 code `0x5f1910`-`0x5f2464` as well.
- The compiler of the remaining code at `0x64b900`-`0x65912e`.

## Units left out

- `0x650c40`, `0x650e10`, `0x6582d0` and `0x658570`, mesh strips and the NVIDIA DXT library (314 bytes). 13.00.9466 gives all four with `/G5`.
- `0x5eb4f0`-`0x5eb7bc`, 25 short wrappers of the cryptography (293 bytes). Every compiler gives them.
- Units between the stretches: `0x5ed14c`-`0x5ee180` (17, 3,123 bytes), `0x5fc46f`-`0x5fceb0` (21, 2,457) and `0x722e7d`-`0x724000` (16, 446). No source file spans these gaps.
- `0x5e8340`, and the units between `0x62faf1` and `0x62fd1a`. They lie outside the first or last function that only VC6 gives.
- `0x62fd20`-`0x630b56` is the server reporting library of The All-Seeing Eye. [versus-vc5.md](versus-vc5.md) shows Visual C++ 5
  for the same bytes in Versus. The units `0x62fd20` and `0x6300c0` are recorded with VC6 and stay candidates.
- Units in the stretches that are recorded with 13.10.3052 do not cite this note. Their own record names another compiler.

## Second reviewer

A second reviewer had the tables and the program without this text. It found that the first form of the controls lacked `/G5`. It judged the present tables after rebuilding 436
of the rows that 13.00.9466 fails. It named one more switch set, `/Ob0`, which was then run over all of them. Two functions fell. Its verdict: VC6 is shown for the ubi.com code as
stretches, back end 9044 per function. It asked for one source file on both sides of any gap above about 2,048 bytes. The stretches follow that condition. It placed the end of the last stretch at `0x738ec0`. The table shows four functions
behind that address, the last at `0x739350`, that only VC6 gives.
