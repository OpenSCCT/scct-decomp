# Original PC and Steam

The Steam original covers campaign, co-op and Versus. The two native targets have separate hashes, toolchain evidence and progress totals. The desktop Godot conversion and the Unreal modernisation have separate build workflows.

| Target | File in Steam app 13570, build 252084 | Build manifest |
| --- | --- | --- |
| Campaign and co-op | `System/splintercell3.exe` | [Campaign](config/steam-252084-campaign.json) |
| Versus | `Versus/System/SCCT_Versus.ex` | [Versus](config/steam-252084-versus.json) |

The small Versus launcher has the extension `.exe`. Select the `.ex` payload for the original game. The [research environment](../../re/README.md) identifies Enhanced and Reloaded builds separately.

## Identify the installed binaries

Run the examples from `pc/` with Python 3. Set `$game` to your Steam game folder. The tool checks each complete SHA-256 and its code-section inventory before reading an address.

```powershell
$game = 'D:\Games\Steam Games\steamapps\common\Splintercell Chaos Theory'
python workflow.py steam-252084-campaign $game inspect
python workflow.py steam-252084-versus $game inspect
```

## Study a function

Install Capstone 5.0.7 in your Python environment to use the optional `disasm` command. These two measured ranges use the preferred virtual address, followed by the byte count. Output stays on the contributor's machine.

```powershell
python -m pip install capstone==5.0.7
python workflow.py steam-252084-campaign $game disasm 0x11048e10 3
python workflow.py steam-252084-versus $game disasm 0x109467f0 108
```

For decompiler output, set `$ghidra` to Ghidra's `support/analyzeHeadless.bat`. The script checks the supplied image hash, disassembles the function and prints its address, size and pseudocode. Each command creates and removes a fresh project in the ignored `local/` folder. Use Ghidra's environment and JDK instructions for your platform.

```powershell
New-Item -ItemType Directory -Force local | Out-Null
$campaign = Get-Content -Raw config/steam-252084-campaign.json | ConvertFrom-Json
$versus = Get-Content -Raw config/steam-252084-versus.json | ConvertFrom-Json
& $ghidra local ("study-" + [guid]::NewGuid()) -import (Join-Path $game $campaign.file) -noanalysis -scriptPath $PWD -postScript InspectPcFunction.java $campaign.image.sha256 0x11048e10 -deleteProject
& $ghidra local ("study-" + [guid]::NewGuid()) -import (Join-Path $game $versus.file) -noanalysis -scriptPath $PWD -postScript InspectPcFunction.java $versus.image.sha256 0x109467f0 -deleteProject
```

## Function maps

`function_maps/<target>.txt` lists the function boundaries that Ghidra's analysis finds, as
file offsets of each entry point and body interval. The ByteMatch export
(`tools/bytematch.py`) uses them to draw unmatched code as one tile per function; matched
units always take precedence, and code no function covers is grouped per 64 KiB. The files
hold addresses only.

To regenerate a map, analyse the executable, add the entry points in
`function_maps/<target>.seeds.txt` (functions that receipts, exports and class tables
identify but auto-analysis missed), export the inventory and convert it:

```powershell
$t = Get-Content -Raw config/steam-252084-versus.json | ConvertFrom-Json
& $ghidra local scct-map -import (Join-Path $game $t.file) -scriptPath $PWD -postScript ExportFunctionInventory.java $t.image.sha256 local/versus.tsv
& $ghidra local scct-map -process (Split-Path $t.file -Leaf) -noanalysis -scriptPath $PWD -postScript SeedAuthenticatedEntries.java $t.image.sha256 function_maps/steam-252084-versus.seeds.txt -postScript ExportFunctionInventory.java $t.image.sha256 local/versus-seeded.tsv
python ../tools/function_map.py config/steam-252084-versus.json local/versus-seeded.tsv function_maps/steam-252084-versus.txt
```

Ghidra's ranges are analysis estimates: a function may include a jump table or miss a
fragment. They only shape the map; they never affect the matched byte counts.
`function_maps/<target>.tables.txt` adds functions that only tables refer to, which the analysis misses.

## Padding maps

`padding_maps/<target>.txt` lists the alignment padding between functions, which the total of a target leaves out. It also lists the filler between a function and its own switch table.
`tools/padding_map.py` holds the exact rule. A run is made of fill bytes (`0x90` or `0xcc`) or of documented no-operations such as `8d 49 00`. For no-operations the tool disassembles the function before the run. It lists the run only when the function cannot run into it. Install Capstone 5.0.7 for that step, as described above.
A run next to a proved switch table is padding too. Regenerate the map after recording units with switches. A run in front of a table leaves the total only while a receipt proves that table. The tool skips every run inside a routine of an assembly map or a library map.
Two narrow forms carry a word behind their interval. `routine` marks longer filler between two listed math routines. `object` marks linker fill in front of an import jump or a listed runtime routine. Their proofs are in `evidence/versus-last-padding.md`. To regenerate it from the retail executable:

```powershell
python ../tools/padding_map.py config/steam-252084-versus.json (Join-Path $game $t.file) padding_maps/steam-252084-versus.txt function_maps/steam-252084-versus.txt function_maps/steam-252084-versus.tables.txt
```

## Switch tables

A switch keeps its jump table in the code section, after the instructions that a linked unit's `size` covers. The verifier compares every entry with retail. The reports therefore count those entries with the unit (`matched_table_bytes`). `tools/unit_tables.py` finds them from the committed record alone.
A two-level switch has a byte selector table directly behind its jump table. It is compared as well, and counts when the unit's recipe records its length: `ltcg_link.selector_lengths` for a linked unit, `coff_switch_lengths` (both tables) for a unit with `coff_switch_tail`. The input digest covers these fields, and the verifier refuses a length that differs from the one retail's compare instruction gives. A selector table without a recorded length stays uncounted.

## Assembly maps

`assembly_maps/<target>.tsv` lists the routines that were written in assembly, with the evidence for each. The total of a target leaves them out.
`tools/assembly_map.py` describes the format. The rule for adding one is in `AGENTS.md`, "Ruling, 2026-12-22: original assembly". The second part of the Versus list is an owner's decision of its own, "Ruling, 2026-12-23: assembly in a thin C++ shell".

## Library maps

`library_maps/<target>.tsv` lists library functions that the total leaves out because only a compiler without a clean copy at hand can build them. The format is that of the assembly maps. The list is the project owner's decision: `AGENTS.md`, "Ruling, 2026-12-23". `tools/evidence/libsections.c` compares each row with the library, and [the evidence note](evidence/versus-d3dx8-intel.md) shows the command.

## Compile and compare

The first independent [campaign C source](src/campaign/lib/dare/texture_count.c) implements the sound catalogue's count query. Put the Visual C++ Toolkit 2003 compiler (13.10.3052) on `PATH` and install the [objdiff 3.8.3 CLI](https://github.com/encounter/objdiff/releases/tag/v3.8.3). Supply the CLI path using `--objdiff` if your executable is outside `PATH`.

```powershell
New-Item -ItemType Directory -Force local | Out-Null
cl /nologo /O2 /Gy /c /Folocal/texture_count.obj src/campaign/lib/dare/texture_count.c
python workflow.py steam-252084-campaign $game diff sound-texture-count local/texture_count.obj
```

The comparison puts a single-function retail COFF target and the objdiff JSON report under `local/steam-252084-campaign/sound-texture-count/`. Open this directory's [objdiff project](objdiff.json) to inspect the named target and rebuilt instructions. The CLI also checks the entire rebuilt function for byte equality and pending relocations. Comparison output can guide the next source change.

The campaign experiment reproduced three retail bytes under two different compiler settings. The [original toolchain investigation](TOOLCHAIN.md) explains the evidence needed before counting this toward matching progress. The [project guide](../AGENTS.md#receipts) explains verified receipts.

## Verify the complete Steam pass

From the repository root, pass the installed game directory to the verifier.
Pass the x86 compiler paths for Visual C++ Toolkit 2003 13.10.3052, Visual C++ .NET 2002
13.00.9466, VC6 12.00.8804, Visual C++ 5.0 Service Pack 3, MSVC 19.44.35229.0 and Clang 19.1.0.
The .NET 2002 `cl.exe` needs
`LINK.EXE`, `C1.DLL`, `C1XX.DLL`, `C2.DLL`, `MSPDB70.DLL` and `MSOBJ10.DLL` in one folder: the
verifier puts that folder first on `PATH`, and link-time code generation loads `MSOBJ10.DLL`.
For Visual C++ 5.0 pass the VC6 `cl.exe` in a folder that holds the six files listed in the
[toolchain notes](TOOLCHAIN.md#recovered-toolsets-2026-11-22) and no others.
The Toolkit compiler alone
rebuilds 20,300 of the 21,037 PC units; `--skip-unavailable` gates those and
lists the units that need another compiler. The [toolchain notes](TOOLCHAIN.md)
identify the VC6 frontend and backend and the Clang revision used for these builds.

```powershell
python pc/verify_build.py $game --cl $toolkit2003Cl --cl $vc6Cl --cl $vc5Cl --cl $modernCl --clang $clang
python pc/verify_build.py $game --cl $toolkit2003Cl --skip-unavailable
python pc/verify_build.py $game --cl $toolkit2003Cl --skip-unavailable --source 'src/campaign/lib/dare/*' --update-receipts
```

`--source` limits the gate to units with a matching input. `--update-receipts`
records a new receipt for a unit whose inputs were edited, after the rebuilt
unit has reproduced every retail byte; without it an edited input stops the gate.

The verifier checks each complete retail SHA-256 and each source receipt,
compiles in a fresh directory, and compares every byte in each named COFF
function section. Its output includes the retail file offset and length of
each successful comparison.

For functions that refer to other code or data, `link_bindings` records the
preferred retail address and identification of each symbol. The verifier
applies the compiler's i386 DIR32 and REL32 relocations at the function's
retail address. It compares the entire linked section, including address
operands and call displacements. Microsoft's linker independently reproduced
the campaign vector-product, stereo panning and directory-function bodies.
When the compiler emits a pooled constant, the verifier first compares its
complete object section to read-only data at the declared retail address.
For switch tables stored in the code section, it uses the compiler's local
label offsets. The complete comparison includes every jump-table entry.
The object shows where an address is needed. The locked reference supplies
the bytes used only in the final equality check.

## Campaign audio

The retail export table identifies each entry point below. Each measured range
ends immediately after the function's return and excludes the following alignment.
RVA and file offset coincide in the campaign's measured code section.

| Export (without x86 decoration) | Retail RVA | Bytes | Recovered behavior |
| --- | ---: | ---: | --- |
| `SND_fn_lGetSoundTextureCount` | `0x748e10` | 3 | Returns zero. |
| `SND_fn_lGetSoundTextureIdArray` | `0x748e20` | 5 | Returns zero and leaves the output untouched. |
| `SND_fn_lGetSoundTextureId` | `0x748e30` | 8 | Returns âˆ’2 for every input. |
| `SND_fn_lGetSoundTextureName` | `0x748e40` | 5 | Returns zero and leaves the output untouched. |
| `SND_fn_rMulRealRealQuickSnd` | `0x74b1d0` | 20 | Multiplies two signed 16.16 values after discarding eight low bits from each. |
| `SND_fn_fGetDolbyLtCoef` | `0x74b350` | 33 | Looks up the left coefficient and negates it for the second half of the angle range. |
| `SND_fn_fGetDolbyRtCoef` | `0x74b380` | 33 | Performs the same lookup for the right channel. |

The texture stubs establish the stack argument widths. Their unused C argument
types are inferred. Each manifest entry records the compiler and flags used
to reproduce that function.

The Dolby queries reference the retail float tables at image addresses
`0x111e7838` and `0x111e7dd8`. Their C definitions use these fixed addresses
for this build. Both return paths are included in each 33-byte comparison.
The table data is outside the measured ranges.

## Versus data objects

Retail C++ type information identifies the `clData` hierarchy and its virtual
`ExtAlloc::OverrideAllocOperators` base. It also identifies the same virtual
base for `clDataSerialize`. Their constructors install the corresponding
virtual-base tables when constructing a complete object.

The five `clDataRef` methods forward formatting, printing and size queries to
the referenced object. `clDataStrRef` prints a quoted string and measures its
length. `clDataLong` keeps both the network-order integer and the result of
`ntohl`, which it prints in decimal. Several virtual tables share a function
body, and each address counts once. Class names come from RTTI. Method and field
names describe the observed behavior. [C++ source](src/versus/ubi/cldata.cpp) ·
[Integer conversion](src/versus/ubi/cldata_long.cpp)

Visual C++ 6 reproduces these bodies, their alignment and both printf format
strings. The verifier compares the complete writable string literals with the
retail executable's initialized data. The units remain candidates pending
independent evidence of their original compiler and switches.
