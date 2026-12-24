# Campaign: the C runtime, built with Visual C++ 7.1

2026-12-24. This note supports `recipe_evidence` for byte-exact Campaign units of the C runtime, `0x6317a9`-`0x64b784`, that are built with 13.10.3052. The library comparison and the
switch table cover 122 units (14,245 bytes): 118 recorded with the runtime's long list of switches, three with `/O1` alone and one with `/O2`. The last one, `0x63296f`, is a five-byte jump. It cites
[campaign-vc71-o2.md](campaign-vc71-o2.md). Addresses are file offsets, which equal RVAs here.

## The compiler

The library itself is the evidence. The Visual C++ Toolkit 2003 has the runtime ready-made: `libcmt.lib`, 2,937,240 bytes. Each of the 122 units is, byte
for byte, a function of an object in it. Only fields that the linker fills were left out of the comparison. Their positions agree with the
relocation table of the program. [campaign-vc71-crt-controls.tsv](campaign-vc71-crt-controls.tsv) names the object and the function for every unit.

- All these objects carry the stamp of product `0x5f`, build 3052. That is the C compiler of 13.10.3052.
- [campaign-vc71-o2.md](campaign-vc71-o2.md) compares the single-threaded runtime of the Toolkit with that of Visual Studio .NET 2003, built with
  13.10.3077. All paired functions are identical. Which of the two libraries Campaign links cannot be told from the code. The units therefore name 13.10.3077 as
  `original_compiler`, as in that note.
- [library-code.md](library-code.md) reaches the same result by another way, from the symbols of a second program that links this runtime.
- 117 of the units have exactly one counterpart in the library. The other five have the same code as a sibling function there. The table counts them. Their place decides: the
  74 library objects involved lie whole and in their own order in retail, all 183 functions of them.
- As a control, the same comparison with the runtime of Visual C++ 6 SP6 gives 19 of the 122.
- The rebuilds alone would not show the compiler. 13.00.9466 gives 101 of the units from the same sources.

## Switches

The units were rebuilt from their sources with 13.10.3052:

| switches | units identical | bytes identical |
| --- | ---: | ---: |
| as recorded | 122 of 122 | 14,245 of 14,245 |
| `/O1` alone | 118 | 13,403 |
| `/O1 /GS` alone | 122 | 14,245 |
| `/O2` for `/O1` | 5 | 129 |
| `/Od` for `/O1` | 1 | 5 |
| `/Ox /Os` for `/O1` | 116 | 12,858 |
| without `/GS` | 118 | 13,403 |
| without `/Zp8` | 122 | 14,245 |
| with `/Oy-` | 57 | 9,335 |
| with `/Oi` | 116 | 12,858 |
| with `/Gz` | 25 | 2,475 |
| with `/GX` | 122 | 14,245 |

`/O1` is established. `/GS` is established by the four units that need it. The evidence records these two, or `/O1` for the three units built without `/GS`. The other switches of the build command
change no byte of these units. They are no claim about the original.

## What is not established

- That Microsoft used exactly the recorded list of switches.
- Anything about functions of the runtime that are not rebuilt. Some of them are written in assembly.

## Second reviewer

A second reviewer had the table and the program without this text. It repeated the comparison with its own code for all 122 units and found no error. The counts for the 74 objects, for Visual C++ 6 SP6 and
for 13.00.9466 are its own. It called `/O1` without `/Oi`, `/Gz` and `/Oy-` established, `/GS` for four units, and nothing else.
