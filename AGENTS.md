# AGENTS.md: project guide for matching work

This file is the project profile for the [code rules](docs/code-rules/rules.md). Read it before
writing or reviewing source here. Where it and the rules disagree, this file wins; where it and a
tool disagree, check the tool before bending the source.

## What counts

The campaign's product is readable source. The headline number is **matched under the rules**:
units whose bytes match *and* whose source passes every **[match]** rule (R1, R2, R4, R13, R17,
R18). Bytes matched is the second number. Report both, every time.

| status | meaning | where it is recorded |
| --- | --- | --- |
| candidate | every byte of the unit is rebuilt from committed source | the unit's `match` receipt |
| verified | candidate, plus reviewed evidence of the original compiler and flags | `recipe_evidence` |
| matched under the rules | the unit's source passes every [match] rule | computed by `rules`, never by hand |
| `MATCH-PENDING` | bytes match, a [match] rule fails: open work, not progress | computed by `rules` |
| `ORIGINAL-ASM` | the evidence shows the original was written in assembly | listed apart, counted neither way (Versus: `pc/assembly_maps/`, outside the total) |
| left-out library function | a ready-made library function that only a compiler we have no clean copy of can build, on the owner's list | outside the total, counted neither way (Versus: `pc/library_maps/`) |

A byte-exact unit is always kept. A style rule the bytes defeat gets
`// RULE-EXCEPTION: <rule>, <reason the bytes give>` at the code. A [match] rule cannot be
excepted: the unit stays `MATCH-PENDING` until the real source is found.

Passing the checker is necessary, not sufficient. Its rows are deliberately narrow, so a unit can
pass them and still fail the reader test (a padding array with an innocent name, an invented
confident name, a merged variable). Review decides those; see "Review" below.

## Compilers and dialect (R22)

| target | original toolchain, from the binary | rebuilt with |
| --- | --- | --- |
| Campaign (`System/splintercell3.exe`) | Microsoft C/C++ 13.10.3077 (Visual Studio .NET 2003), linker 7.10, static C runtime; see [pc/TOOLCHAIN.md](pc/TOOLCHAIN.md) | Visual C++ Toolkit 2003, 13.10.3052, shown code-identical in [the Campaign basis](pc/evidence/campaign-vc71-o2.md) |
| Versus (`Versus/System/SCCT_Versus.ex`) | linker 7.00.9466 with `/LTCG`; mostly Microsoft C/C++ 13.00.9466 (Visual Studio .NET 2002) objects, many compiled `/GL`, beside some from 13.10.3077; see [versus-vc70-9466.md](pc/evidence/versus-vc70-9466.md) and [versus-vc70-switches.md](pc/evidence/versus-vc70-switches.md) | 13.00.9466 for the units recorded with it (through a link step where the unit has `ltcg_link`), 13.10.3052 where [the Versus basis](pc/evidence/versus-vc71-o2.md) covers the unit |
| Versus, the server reporting library for The All-Seeing Eye (file offsets `0x2b9a80`-`0x2ba870`) | Visual C++ 5 with `/G6`, service pack unknown; see [versus-vc5.md](pc/evidence/versus-vc5.md) | the passes of Visual C++ 5.0 Service Pack 3, 11.00.7303, started by the VC6 `cl.exe`; see [pc/TOOLCHAIN.md](pc/TOOLCHAIN.md#recovered-toolsets-2026-11-22) |
| PS2 programs | not yet established | nothing verified |

Write only what Microsoft C/C++ 13.10 accepts with the unit's recorded flags:

- **C units are C89.** Declarations sit at the top of a block. No `for`-loop declarations,
  `stdint.h`, `stdbool.h`, designated initializers, compound literals or variable-length arrays.
  `//` comments, `__int64`, `__forceinline`, `__declspec`, `__cdecl`, `__stdcall` and `__fastcall`
  are accepted.
- **C++ units are C++98.** No `nullptr`, `auto`, `enum class`, `override`, range `for`, `static_assert`.
  A variable declared in a `for` header stays in scope after the loop unless the unit's flags
  say `/Zc:forScope`. `wchar_t` is `unsigned short` unless the flags say `/Zc:wchar_t`: the
  Campaign exports mangle wide strings as `PBG`.
- **The Visual C++ 5 unit** must also build with that compiler, which has no `__forceinline`.
- **Rejected outright:** `__attribute__`, `regparm` and every other GCC or Clang spelling. A
  unit that needs one was not written the way the original was.

A unit recorded against any other compiler (MSVC 19.x, Clang, VC6 where no evidence names VC6
objects, GCC for the PS2) is a lead. Re-verify it with the period compiler before building on it:
`pc/verify_build.py` skips nothing silently and prints which compiler each skipped unit needs.

## Evidence sources (R6, R7, R12, R20)

In order of weight:

1. **The retail executables**, verified against the manifest hashes: the Campaign export table
   (150 names), the engine's class registrations (every `UClass` records its name, size and
   super class, and its placement constructor installs its vtable), UnrealScript native
   registration tables, wide-string allocation tags, error and log strings, `__FILE__` paths,
   vtables. Run-time type information exists only for the ubi.com library classes (163 type
   names in Campaign, 152 in Versus): the engine's own classes carry none.
2. **Named C runtime objects** of the Visual C++ Toolkit 2003 libraries
   ([how they were compared](pc/evidence/compare_libraries.py)).
3. **Sibling builds of the same engine that shipped with symbols.** They name functions, classes,
   translation units and, in one case, types. Index them with
   [`tools/evidence/symindex`](tools/evidence/README.md); the indexes stay under `local/evidence/`.

   | build | what it carries | SHA-256 of the indexed file |
   | --- | --- | --- |
   | *Splinter Cell* PS2 demo, SLED-51472 (2003-01-15), `SLED_514.72` | symbol table, CodeWarrior DWARF 1 `.debug` and `.line` sections: functions, globals, types | `2082c55a0376607887060589fc6a6798a3609e7c787d3c314a39ca20f0c7efe7` |
   | *Splinter Cell* PS2, SLUS-20652 (2003-03-03), `LOADER.PS2` | symbol table and debug sections of the boot loader | `138983093dd9c47ef5d1f1c0e008195efa9d71fc9aea6113de81073207c79f2e` |
   | *Pandora Tomorrow* PS2 trial, TLES-52149 (2004-03-25), `TLES_521.49` | symbol table: 13,528 functions with mangled signatures, including the network overlay | `70ff0ab494fea445669ae3d7934c5c48823cf053dd8064e7062576dda3e21568` |
   | *Double Agent* PS2, SLUS-21356 (2006-06-20), `SC4_OFF.MAP` | linker map: every symbol with its library and object file | `cad479fa966a51d157d6d8077e08495dfd804549bf0eb4cd7ab34e8a5e038abc` |
   | *Double Agent* PS2 preview, SLES-53826 (2006-06-22), `SC4_OFF.MAP` | the same, one build later | `ed8e6f3421c842f10584e18308be608924e59484b9576f4303c28007028aa32a` |
   | *Essentials* PSP, ULES-00281 and ULUS-10070 (identical files), `…SPLINTERCELL.PRX` | symbol table: 9,361 functions with mangled signatures | `5b03a8042fd598452e08674f71a9b58f8ffd244ed7d90bde9601bc7a6f88a400` |
   | *Essentials* PSP, multiplayer module, `…SPLINTERCELL_M.PRX` | symbol table: 9,550 functions | `45dcbfa4cda7d88f6b8a1d366425d573bf4f2ed19d4dec03c4d8467d0077e945` |

   A sibling build names a Chaos Theory function only once the function is identified
   independently: by an export, a native registration entry, a vtable slot of a class its
   registration names, or a string it prints. The sibling then supplies the owning class, the parameter types and the
   spelling. It is a different game on a different compiler: never copy an offset, a size or a
   layout from it without the Chaos Theory bytes agreeing.
4. **Other Windows programs that shipped with symbols**, for library code only. Where one links
   the same static library object as Chaos Theory, the function is byte-identical apart from
   link-time operands, and its name, library and object transfer.
   [pc/evidence/library-code.md](pc/evidence/library-code.md) records the comparison and
   [library-functions.tsv](pc/evidence/library-functions.tsv) lists 701 functions it names: the
   Visual Studio .NET 2003 runtime, D3DX and the Microsoft Layer for Unicode. Check that list
   before reconstructing a function: a library function is named from its library and grouped
   by its object, never given an invented name. No name is ever taken from another program's
   game code, however exactly a short function matches.
5. **Sources that stay out.** The [provenance rules](https://github.com/OpenSCCT/OpenSCCT/blob/main/re/PROVENANCE.md)
   hold here: game files and anything derived from them live in `local/`; short identifiers
   (class, function and field names, addresses) may be committed, code may not. Licensed engine
   source and headers, SDK source and leaked material are never a reference, not even to check a
   match.

Record where a name comes from. An invented name is allowed and is recorded as invented in the
unit's `identification`; it is never presented as original.

## Naming style, by module (R8, R28, R29)

The style follows the evidence of each module's own code. Mixing two styles in one module is
worse than either.

| module | style | examples from evidence |
| --- | --- | --- |
| Unreal engine and game code (Core, Engine, Echelon packages, drivers) | C++. Classes carry `U` (object), `A` (actor), `F` (plain struct), `T` (template), `E` (enum). Methods and members are `PascalCase`; booleans start with `b`; globals start with `G`; script natives are `exec<Name>` taking `( FFrame& Stack, void* const Result )` | `UObject::execDot_VectorVector`, `AActor`, `FFrame`, `TArray` |
| Sound library (the `SND_` exports) | C. `SND_fn_<result><Name>`, where the result letters are Hungarian: `v` void, `b` boolean, `l` long, `ul` unsigned long, `uc` unsigned char, `r` fixed-point real, `f` float, `p`/`pv`/`pst` pointers, `sz` string, `h` handle, `e` enum, `td` typedef'd value | `SND_fn_lGetSoundTextureCount`, `SND_fn_rMulRealRealQuickSnd`, `SND_fn_pvMallocSnd` |
| C runtime | Microsoft's own names | the named VC7.1 runtime objects |
| anything not yet identified | the placeholder patterns below, never a confident invented name | |

Most committed sources predate this profile: they are C stand-ins for C++ members, with invented
`noun_verb_<rva>` names. Those names are placeholders (R7): open naming work, reported by the
checker, not a failed match.

**Placeholder patterns** the checker reports: `FUN_`, `DAT_`, `sub_`, `unk_`, `local_`, `param_`,
`field_0x`, `uStack`, `iVar`, `m_Unk`, `UnkType_`, `VirtualSlot<n>`; numbered generic names
(`temp1`, `ptr2`, `arg1`, `v3`); and address-like names, a prefix followed by six to eight hex
digits (`cleanup_1fdb50`, `array_tag_7b7b08`, `r007710`).

**Unknown members** are named by offset, `unk_<hex offset>`, and cover only a range no recovered
code touches (R27). `gap`, `unknown`, `reserved`, `before_<member>` and `unused` name no offset;
the checker reports them.

## Layout (R23, R32, R33, R35)

- Four-space indent, K&R braces, as the committed sources have. One statement per line.
- **Versus files lie in `pc/src/versus/<folder>/`,** one folder for each part of the program: `core`, `math`,
  `object`, `script`, `engine`, `level`, `actor`, `collision`, `render`, `d3d`, `materials`, `mesh`, `sound`, `net`,
  `service`, `gui`, `menus`, `magma`, `game/` (the game itself, with `pawn`, `player`, `camera`, `gadgets` and others),
  `ubi` and `lib/` (libraries by name). A file is named after its class or its job, in snake_case, without a prefix, an
  address or a work item number. Functions of one class stand together. Functions nobody has identified go to the
  folder's `unidentified.cpp`. Includes are relative to the including file. Files that Campaign units read stay
  directly in `pc/src`.
- **Campaign files lie in `pc/src/campaign/<folder>/`,** with the same rules for names and includes. An area that both
  programs have carries the folder name of Versus. Campaign alone has `navigation`, `physics` (the engine's side of
  Havok), `terrain`, `water` and `netz` (the co-op session over Quazal Net-Z and the ubi.com lobby). `lib/` holds
  `havok`, `humanik`, `quazal`, `dare` (the sound library with the `SND_` exports), `vorbis`, `ogg`, `win32`
  (declarations of imported functions) and others by name. `containers` holds template instances whose owners lie in
  many folders. `classes` holds generated constructors, destructors and registrations of many classes. A folder's
  `<folder>_globals.h` declares the globals nobody has named yet. Files that Versus units read as well stay directly in
  `pc/src` under their old names.
- A unit opens with `/* unit.c -- purpose */` (or `//` in C++), then its includes, its data, its
  functions in binary order.
- Every function has a header comment naming it. Say what it does only when that is known;
  otherwise the name alone, or a `guess:` line.
- 100 columns.

Neither executable ships line information, and no committed source uses `__LINE__`, `__FILE__`
or `assert`, so layout changes cannot change the bytes. They do change the unit's receipt: see
"Receipts" below. Formatting goes in its own commit.

## Where unfinished work lives

`src/` holds only units with a byte receipt. A reconstruction that does not yet match stays
under `local/` or on a branch; it is never parked in `src/` behind an `#if`. `#if 0` and
"kept for reference" blocks are not source (R37).

## Commands

Set `$game` to the Steam folder and `$cl` to the Toolkit 2003 `cl.exe`
(SHA-256 `9e45887874de83876ada2adc9943daa9094d1c1f1f9c3d93eac5ad57a1cbee2a`).

| step | command |
| --- | --- |
| per-function check | `python pc/workflow.py <target> $game diff <unit> <object>` |
| byte gate, one lane | `python pc/verify_build.py $game --cl $cl --skip-unavailable --source 'src/campaign/lib/dare/*'` |
| byte gate, everything this compiler builds | `python pc/verify_build.py $game --cl $cl --skip-unavailable` |
| byte gate, complete | `python pc/verify_build.py $game --cl … --cl … --clang …` with every recorded compiler |
| build the rule checker | `cc -std=c99 -O2 -Wall -Wextra -o local/bin/rules tools/rules/rules.c` |
| `rules`: both numbers | `local/bin/rules` |
| `rules`: every finding | `local/bin/rules --findings` |
| `rules`: why one unit is pending | `local/bin/rules --explain <unit id>` |
| `rules`: functions that reach an original assembly helper | `local/bin/rules --helpers` |
| regenerate the reports | `python tools/progress.py report`, `local/bin/rules --json reports/rules.json`, then `python tools/progress.py badges` |
| tests | `python -m unittest discover -s tools`, `sh tools/rules/test_rules.sh`, `sh tools/evidence/test_symindex.sh`, `sh tools/evidence/test_libsections.sh` |

### Receipts

A unit's receipt binds the hash of every input file. Editing a source, even a comment,
invalidates the receipts of every unit that lists it. After an edit:

```text
python pc/verify_build.py $game --cl $cl --skip-unavailable --source 'src/<files>' --update-receipts
```

The verifier rebuilds each affected unit, requires every rebuilt byte to equal retail, and only
then records the new receipt. A unit whose compiler was not supplied is skipped and keeps its
stale receipt, which CI rejects: never edit a source whose units you cannot rebuild.

### System headers

A unit that uses the compiler's own library (`#include <vector>`, `<map>`, `<list>`, `<string>`)
says so with `"system_headers": {}` in its record. Its build then sees the toolchain's own
`include` folder through `INCLUDE` (the nearest `include/yvals.h` above the recorded `cl.exe`;
for VC5, VC6 and VC7.0 put the period headers beside `local/toolchain/<toolset>/bin`). The first
`--update-receipts` run (which also records a unit that has no receipt yet) fills the field with
the headers the compile read and their SHA-256; later gates stage only those headers and require
the compile to read exactly them (`/showIncludes`, or `/E` for VC5 and VC6), so another header set fails.
bindgen never lists a system header as an input and binds the library's out-of-line calls like
any other. Write the library as the original did: `std::` types, explicit instantiation for a
library function emitted on its own, no retyped containers.

## Lanes and merging

- Lanes are disjoint by source file. A lane that renames or retypes something shared owns the
  header that declares it and runs alone, or after the lanes that include that header.
- Fix in tiers, one commit each: [free] changes (comments, banners, layout) first, then each
  [checked] or [evidence] change with its gate run. Never mix formatting with code changes.
- A fix that breaks a match is reverted or reshaped, never kept.
- Before a merge: rebase, run the byte gate for the lane from a clean rebuild, run `rules` and
  compare with the main branch, regenerate both reports, and read a sample of the changed
  functions against the reader test.

### Review

The checker cannot see these; a reviewer must:

- a struct member array that only pushes later members into place (`unsigned char fields[0x1cc - 4]`);
- a one-member struct wrapped around an argument to steer how it is passed;
- one local reused for two meanings; a temporary with no meaning;
- a confident invented name or description;
- a `BUG:` or `NOTE:` label on code a simpler source would also produce;
- a `RULE-EXCEPTION` that excuses fake code.

Send a fakematch back as `MATCH-PENDING`. Never rewrite it during a merge.

## Rule changes

No rule has changed. Tightening or relaxing a rule is a maintainers' ruling, recorded here with
its reason, and the checker changes in the same commit. Eight rulings were open; the decisions
made on them are in "Decisions, 2026-11-22" below. The open questions are kept here as written:

1. **Members written as free functions.** 463 definitions are `__fastcall` functions whose
   second parameter is never read: a C spelling of a C++ member, with a dummy standing in for
   EDX. R12 asks for the method. The checker reports them as advisory; making the pattern
   [match] is mechanical if the maintainers want it. Its companion is the one-member structure
   wrapped around a stack argument (`struct ArraySize { int value; }`): where a lane has met
   one it is marked `FAKEMATCH` at its declaration, which the checker does block, but most
   files outside the two finished lanes still carry unmarked ones.
2. **Unwind funclets and frame-handler stubs as units.** The compiler emits these for a parent
   function's exception states. The C that reproduces them alone uses `volatile` globals as
   state flags, which R17 blocks. They may be better counted with their parent function than
   as functions of their own.
3. **Period compiler as a condition of a match.** Candidates that only Clang or MSVC 19.x
   reproduce are leads, not matches of 2005 source.
4. **One source function counted at several addresses.** 159 source functions are each the
   receipt of several retail functions: 2,034 units and 84,097 bytes, one of them at 106
   addresses. Retail keeps a separate copy at every address, so the original had that many
   functions (template instantiations or inline copies, most likely), and a faithful source
   has each of them (R34). `rules` counts these as `one_function_several_addresses`; whether
   they block a match is not decided.
5. **Library code and compiler-generated code as units.** 139 units are Microsoft library
   functions (63 runtime and D3DX functions, and the 76 Versus "Windows dispatch" units, which
   are `unicows.lib`), and 945 more are byte-identical to compiler-shaped code in unrelated
   programs, 437 of them scalar deleting destructors
   ([evidence](pc/evidence/library-code.md)). Library units belong in a category of their own,
   as the `crt_` units already are, under the library's names. A deleting destructor is not a
   function anyone wrote: its source is the class whose virtual destructor makes the compiler
   emit it.
6. **One header for two programs.** Campaign and Versus are two engine branches with
   different layouts of the same classes. The shared `unreal_*.h` headers declare both, the
   Versus variant under `#ifdef SCCT_VERSUS` (defined by `versus/build.h`, which every Versus
   unit includes first). R37 keeps conditionals for build variants the original had, and
   these are two sources, not two builds of one. Headers per program would say that more
   truthfully; the split is mechanical and the checker already scopes R1 to one program.
7. **Units that imitate a link-time convention.** Versus was linked with link-time code
   generation ([toolchain notes](pc/TOOLCHAIN.md#link-time-code-generation-versus)), and the
   verifier can now rebuild such a unit through a link step (`ltcg_link`, with the 13.00.9466
   compiler and its linker). Forty Versus classes still reproduce a link-time destructor
   convention through a stand-in compiled alone (`TArrayLtcg` in `campaign/containers/link_time_arrays.h`, marked
   `FAKEMATCH`). Their real source is a plain `TArray<T>` member built with `ltcg_link`;
   whether to keep the per-file receipts until then is not decided.
8. **Standard library code typed in again.** The verifier builds a unit from its listed
   inputs only, with no SDK include path, so units that instantiate the compiler's own
   containers retype them (`campaign/magma/vector_insert.cpp`, `container_algorithms.cpp`, `container_nodes.cpp`) and the
   sound and runtime units declare the few Win32 and C functions they call. R6 asks for the
   real header. Until the verifier can take the Toolkit's include directory, the checker
   holds such a unit to the same rows as any other: the vector insert's
   `if ( Count == 0 ) ; else if …` is flagged as an empty `if` although the Toolkit's own
   `<vector>` is written that way.

### Decisions, 2026-11-22

Made by the orchestrator under the project owner's delegation, so the owner can revisit them. None of
them changes the checker.

1. **Members written as free functions:** advisory, as now. Making the pattern [match] would flag 463
   functions whose class layouts are not recovered yet.
2. **Unwind funclets and frame-handler stubs:** they stay separate units. Their volatile state flags remain
   R17 until real source is found. Counting them with their parents waits until the parents match.
3. **Period compiler as a condition of a match:** a candidate that only Clang or MSVC 19.x reproduces stays a
   lead. Source written for 2002 and 2003 compilers must build with those compilers.
4. **One source function at several addresses:** not a blocker. The checker keeps reporting it for review
   (R34).
5. **Library and compiler-generated units:** they get a category of their own, as the `crt_` units already
   do. The progress reports do not have that category yet, so the totals stay as they are until the
   reporting tool changes.
6. **One header for two programs:** the shared headers keep their `SCCT_VERSUS` conditionals for now.
   Splitting them would touch every unit in both programs and invalidate their receipts. It is a dedicated
   lane, to run after the shared-header R1 and R2 work.
7. **Link-time convention stand-ins:** `TArrayLtcg` stays, marked `FAKEMATCH`, until each class has an
   `ltcg_link` replacement. That is a lane of its own.
8. **Standard library code typed in again:** R6 is the target. The verifier now takes the toolchain's include
   directory for units with `system_headers` (see "System headers"); retyped containers are replaced as lanes
   reach them. The engine's node allocators (`container_nodes.cpp`) do not yet build from `<xtree>`/`<list>`:
   the Toolkit's placement `new` is `throw()`, which adds a null check the retail nodes lack.

### Ruling, 2026-11-29

Made by the project owner during a one-hour Versus byte-match push ("just add the evidence it needs
without the overly strict match label"), and recorded by the orchestrator. It relaxes what counts as
`verified` for Versus; the checker is unchanged, because it reads `recipe_evidence` as before.

- **A byte-exact Versus unit counts as verified on its recorded recipe** when it was rebuilt with
  13.00.9466 or 13.10.3052, even where the bytes do not single out that compiler or its switches. Such a
  unit cites [versus-recorded-recipe.md](pc/evidence/versus-recorded-recipe.md), which says what is and is
  not established for it. Reason: the stricter notes left byte-exact code uncounted on the published
  byte-match percentage whenever both period compilers reproduced it.
- A unit that qualifies under a stricter note cites that note instead. Units recorded with VC6 or
  MSVC 19.x, and `ORIGINAL-ASM` units, are not covered and stay as they were.
- The [match] rules are untouched: a unit counted this way is still `MATCH-PENDING` when its source fails
  one.

### Ruling, 2026-12-22

Made by the orchestrator under the project owner's delegation ("do what you think is best"), so the owner can
revisit it. It extends the ruling of 2026-11-29 to VC6. The checker is unchanged.

- **A byte-exact Versus unit recorded with VC6 counts as verified on its recorded recipe** when it lies in one of
  the three blocks of [versus-vc6-9044.md](pc/evidence/versus-vc6-9044.md), and it cites that note. Reason: the
  earlier exclusion rested on a misreading. The Rich header lists 71 C++ objects with exactly the stamp the project's VC6
  toolset writes, beside the single build 8799 object that the older note mentions.
- **The unwind section of such a unit counts with it** and cites [versus-vc6-unwind.md](pc/evidence/versus-vc6-unwind.md).
  The compiler emits it together with its function. The linker placed it outside the blocks.
- Other VC6 units outside those blocks, MSVC 19.x units and `ORIGINAL-ASM` units stay uncounted.
- The [match] rules are untouched: these units are `MATCH-PENDING` when their source fails one.

### Decision, 2026-12-23: Visual C++ 5

Follows the orchestrator's instruction to record these units under a note of their own. The owner can revisit
it. The checker is unchanged.

- **A byte-exact Versus unit recorded with Visual C++ 5 counts as verified** when it lies at file offsets
  `0x2b9a80`-`0x2ba870`, and it cites [versus-vc5.md](pc/evidence/versus-vc5.md). Reason: five of its seven
  functions, 3,475 of 3,538 bytes, differ with every other compiler tried. For that range the note replaces
  the third block of [versus-vc6-9044.md](pc/evidence/versus-vc6-9044.md), which starts at the same offset.
- Units recorded with Visual C++ 5 anywhere else stay uncounted until evidence names it there.
- The [match] rules are untouched.

### Ruling, 2026-12-22: padding

Made by the project owner: "don't worry about the padding - ignore that for the total".

- **Alignment padding between functions is not part of the Versus total.** `pc/padding_maps/` lists it and
  [`tools/padding_map.py`](tools/padding_map.py) defines it: 1 to 15 bytes between the end of one function and a
  function that starts there on a 16-byte boundary. No source produces it. `reports/progress.json` shows it as
  `padding_bytes`.
- The bytes are all `0x90`, all `0xcc`, or a sequence of the multi-byte no-operations that compilers and assemblers
  document as filler. The same no-operations, 1 to 3 bytes long, count in front of a switch table that a unit's
  receipt proves. The orchestrator added both forms on 2026-12-23 as part of this ruling. The owner can revisit them.
- A multi-byte run and a run in front of a table need one proof more. The retail bytes must show that the code before
  the run never runs into it. A run without that proof stays in the total.
- Everything else stays in the total: jump tables, alignment inside a function, longer runs and code nobody has
  identified. A listed byte that a unit covers counts as code again. The decision of 2026-12-23 below makes two narrow
  exceptions.
- Campaign has no padding map, so its total still includes padding.

### Decision, 2026-12-23: the last padding

Made by the orchestrator under the project owner's padding ruling of 2026-12-22. It is no new answer from the owner,
who can revisit it. [versus-last-padding.md](pc/evidence/versus-last-padding.md) proves each run.

- **Filler of 16 to 47 bytes between two listed D3DX8 math routines leaves the total: 8 runs, 201 bytes.** Both
  neighbours must be on the assembly map or the library map. The second one must start on a 32-byte boundary. The run is
  a sequence of the documented no-operations. Linker fill (`0xcc`) may follow them only where the library object behind
  it states its alignment. One run has that form.
- **1 to 3 bytes of linker fill in front of an object with a 2-byte or 4-byte boundary leave the total: 4 runs, 5
  bytes.** All bytes are `0xcc`, fewer than that alignment. Behind them stands a proved import jump or a listed
  assembly routine whose library object states its alignment.
- In both forms the code before the run must stop. Nothing may lead into the run. A run that fails one test
  stays in the total.
- The map marks these runs with the word `routine` or `object`. The rule for all other padding is unchanged.
- Twelve map rows were corrected as well. Four rows of `pc/function_maps/steam-252084-versus.tables.txt` ran two functions
  together. Three more included a switch table. Three routines on the assembly map started 16 bytes too early, in the
  filler. Two others left out six bytes of filler inside the routine.
- This removed 214 bytes from the total: 250 bytes more padding, 36 bytes less assembly. It raised the matched
  percentage by 0.0075 points without any new match.

### Decision, 2026-12-22: import jumps

Made by the orchestrator, so the owner can revisit it. The linker writes a six-byte jump for each imported function
that a source calls without `__declspec(dllimport)`. A unit with an `import_thunk` record reproduces it with the
period linker and checks the import against retail's import directory
([evidence](pc/evidence/versus-import-thunks.md)). These units count, as the other library and compiler-generated units
do until the reports have a category for them (decision 5 above). The calls in `versus_import_*.cpp` are scaffolding and say so.

### Ruling, 2026-12-22: original assembly

Made by the project owner: "I'm happy to leave out the assembly batch". It gives `ORIGINAL-ASM` its effect on the
Versus total.

- **A routine whose whole body was written in assembly is not part of the Versus total, matched or not.**
  [`pc/assembly_maps/`](pc/assembly_maps/steam-252084-versus.tsv) lists each one with its evidence. `reports/progress.json` shows
  their size as `assembly_bytes`.
- Adding a routine raises the percentage. It therefore needs evidence in the retail bytes, and two reviewers
  who judge separately must both find assembly. Being hard to match is not evidence. Neither is a missing compiler.
- A C++ function that contains an assembly block stays in the total and counts when it matches as C++, apart
  from the 26 routines of the second ruling of 2026-12-23. The output of any compiler stays in too. This first
  included the Intel C++ code in the Direct3D math library. The first ruling of 2026-12-23 reversed that for a
  named list.
- Of 125 candidates, 85 qualified (28,995 bytes). The other 40 stayed in the total or are not routines.
- One more qualified on 2026-12-23: `__security_check_cookie` of the C runtime (`0x2c3501`, 14 bytes). Two reviewers
  found assembly separately.

### Ruling, 2026-12-23: D3DX8 functions built with Intel C++

Made by the project owner: "Leave them out".

- **The 48 functions in [`pc/library_maps/`](pc/library_maps/steam-252084-versus.tsv) (10,014 bytes) are not part of
  the Versus total.** Microsoft shipped them ready-made in `d3dx8.lib`. Intel C++ 4.5 and the Special Edition W2.0
  built them, as the image itself records. No clean copy of either compiler is at hand
  ([evidence](pc/evidence/versus-d3dx8-intel.md)). `reports/progress.json` shows their size as `library_bytes`.
- This raised the matched percentage from 99.27 to 99.62 without any new match.
- They are not `ORIGINAL-ASM` and no report may call them that. Some are an assembly block in a C++ shell. They are on
  the list because Intel C++ made the shell.
- The library's other functions follow the general rules. Its assembly routines are on the assembly map. The rest stays in
  the total, matched or not. That includes the functions that mix C++ with an assembly block and that a Microsoft
  compiler built. The question put to the owner covered those too and called them impossible to rebuild. That was wrong:
  sources that build their exact bytes exist. The next ruling settles which of them are assembly routines.
- The list is closed. A missing compiler is still no evidence for anything else, and only the owner adds a row.
- A row leaves the list when a counted unit rebuilds the function. The tools then return its bytes to the total.

### Ruling, 2026-12-23: assembly in a thin C++ shell

Made by the project owner: "yes, leave those 25 out as original assembly".

- **26 more routines (4,375 bytes) are `ORIGINAL-ASM` and leave the Versus total.** They are the second part of
  [`pc/assembly_maps/`](pc/assembly_maps/steam-252084-versus.tsv). 22 belong to the D3DX8 library and four to the engine.
- Assembly does the work in each of them. What C++ there is comes to parameters, locals and a return. `appMemcpy` also
  tests a global flag to choose between its two assembly blocks. R18 calls such a body verbatim, so the checker would
  not pass these routines as clean.
- None of the 26 met the two-reviewer rule of 2026-12-22. The reviewers both called 12 of them mixed, split on eight and
  were unsure about four. Two were not judged that way (`0x28d730`, `0x28dc4c`). They are on the list by the owner's
  decision alone.
- The question named 25. It described 26: one of the two processor checks had been left out of the count.
- Four of the 26 are 3DNow! leaves without any sign of C++. At least one of the two reviewers was unsure about each,
  because intrinsics might have made them. Written with intrinsics, three of them get a stack frame that retail lacks.
  `x3d_D3DXMatrixfDeterminant` was not tried that way.
- This raised the matched percentage by 0.15 points without any new match. Sources that rebuild 20 of the 26 exist
  as uncounted units and stay in the tree.
- The list is closed. A function whose control flow, calls or calculations are partly C++ stays in the total and counts
  when it matches. Six D3DX8 functions are of that kind: `0x28dd16`, `0x28ddf9`, `0x295593`, `0x295b6c`, `0x295cf4` and
  `0x295f1a`.

## Tooling

New tooling is written in C (C99, standard library only, one file per tool, built with one
`cc` line). Avoid adding Python. The existing Python tools stay as they are; extend them only
where the change belongs to their own job, as the verifier's receipt update does.

Before a batch of matching lanes, and again after every three, ask whether a tool would save
more time than it costs. The known candidates, most valuable first:

- **A binding generator.** Both finished lanes wrote a throwaway script that derives a unit's
  `link_bindings` and `inputs` from the relocations of its compiled function, its includes and
  the retail operands. Every lane that moves declarations into headers needs it.
- **A DWARF 1 reader for `tools/evidence`.** The *Splinter Cell* PS2 demo carries CodeWarrior
  DWARF 1 for the engine and for the whole sound library: structure members, parameters,
  locals, file-statics and translation units. `symindex` reads only its symbol table.
- **A vtable-slot table** from the retail images, so the checker can test R13's slot row.
- **A prefix-copy check** for R1, and an evidence lookup from a unit to its sibling symbols.

## Original assembly helpers

R18 allows an inline-assembly helper that the original had. `pc/config/asm_helpers.tsv` lists those
helpers by file and name, each with its proof and evidence sites (`program:address`). A row holds only
for the programs its sites name. Add a row only with positive proof in an evidence note, as in
`pc/evidence/versus-inline-assembly.md`: the same instructions at several unrelated places, and attempts
with each period compiler that never give them. When `memset`, another intrinsic or plain C++ gives the
bytes, the assembly is a trick: replace it or mark it. The helper is one inline function in one shared
header. A function whose main body is assembly is never listed. It stays verbatim or `ORIGINAL-ASM`.
This applies R18 as written and changes no rule. The checker lists every function whose source reaches
a helper (`local/bin/rules --helpers`).

## Marking a fakematch

When a function or declaration reproduces the bytes through a trick and the real source is not
found yet, keep it and write `FAKEMATCH: <what the original is>` in the comment directly above
it. The checker reports the marker as R17, so every unit that names the marked thing is
`MATCH-PENDING` until the real source replaces it. Mark the smallest thing that is fake: the
wrapper structure, the stand-in template, the steering helper.
