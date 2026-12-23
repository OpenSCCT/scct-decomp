# Versus inline-assembly helpers

Rule R18 allows an inline-assembly helper that the original had, inside an otherwise-C function. This note
holds the proof for each helper listed in [asm_helpers.tsv](../config/asm_helpers.tsv). It also says why the
other assembly in the Versus sources is not on that list.

All addresses are file offsets. In `SCCT_Versus.ex` they equal the relative virtual addresses of the code.

## What was compared

**Names.** None of the eight names stands in Versus, its editor or the Campaign. They are working names
and are not offered as original. `ASMTransformPoint` and `ASMTransformVector` come from the project's own symbol
list, which does not say where it has them from. The proof below is about the bytes only.

**Binaries.** The instruction core of each helper was searched in the code of three programs that Microsoft
compilers built with different settings:

- `SCCT_Versus.ex`: mostly 13.00.9466, `/GL` with a link-time step;
- `ChaosTheory_Editor.exe`, shipped in the same folder: frame pointers and no link-time step;
- `splintercell3.exe`, the Campaign: 13.10.3077.

A compiler schedules and allocates registers anew at each place it expands a function. A block of assembly is
copied as it was written.

**Compilers.** Ordinary C++ for the same work was compiled with 12.00.8804 (with and without the Processor
Pack back end), 13.00.9466 and 13.10.3052. The switches were `/O2`, `/O1`, `/Ox`, `/O2 /Oi`, `/O2 /Op`,
`/O2 /Ob1`, `/O2 /Oa`, `/Ox /Oi /Og` and `/Od /Oi`. Each was combined with no processor switch, `/G5` and
`/G6`. The two 13.x compilers also took `/G7`, `/QIfist`, `/G7 /arch:SSE2` and `/G6 /arch:SSE`. The 12.00
compilers also took `/QIfist`. That makes 36 switch sets for each 12.00 compiler and 63 for each 13.x compiler. All 13.x sets
except the `/Od` ones were built a second time with `/GL` and linked with `/LTCG`: 56 more for each.

A second reader tried to refute the list with other sources: 8 spellings of the zeroing, 4 of sine with cosine, 8
of the rounding, 9 of the table roots and 6 of the transforms. Each was compiled on its own, in loops, in callers
with other live values, with constant counts and with `volatile` operands. The compilers were 11.00.7303 (55 switch
sets), both back ends of 12.00.8804, 13.00.9466 and 13.10.3052 (77 sets each). The sets added `/Oy-`, `/Ob0`,
`/Oa /Ow`, `/G3`, `/G4`, `/QI0f` and `/arch:SSE` alone. The Processor Pack back end stopped with an internal error on the
zeroing source in 6 of its sets. Both 13.x compilers also linked the sources with `/LTCG` in 15 sets. No core came out.

| helper | Versus | editor | Campaign | attempts in C++ that gave the core |
| --- | ---: | ---: | ---: | ---: |
| `appMemzero` | 128 | 177 | 0 | 0 |
| `appCycles` | 7 | 258 | 0 | 0 |
| `RoundToInt` | 9 | 6 | 0 | 0 |
| `ASMTransformPoint` | 8 | 20 | 12 | 0 |
| `ASMTransformVector` | 5 | 32 | 49 | 0 |
| `appFastSqrt` | 3 | 4 | 3 | 0 |
| `appFastInvSqrt` | 1 | 1 | 2 | 0 |
| `SinCos` | 9 | 12 | 12 | 0 |

## The helpers

### appMemzero

```text
xor eax, eax / mov ebx, ecx / shr ecx, 2 / and ebx, 3 / rep stosd / mov ecx, ebx / rep stosb
```

These 16 bytes stand at 128 places in 92 matched functions, from the core to the window code. They are the same
bytes at each place, although the functions share nothing but the helper.

- The remainder is always in EBX, whatever the function around it does with its registers.
- `and ebx, 3` stands in front of `rep stosd`. The compilers' own `memset` masks the count between the two
  string instructions: `rep stosd / mov ecx, edx / and ecx, 3 / rep stosb`. That form stands at 25 places in
  the program, none of them in a function with the helper's form.
- At 53 of the places the count is a constant, always a multiple of four: 40 at 0x11f5c, 4 at 0x4ea9d. The code
  still loads it into ECX, shifts it, masks it and runs `rep stosb` for a remainder that is always zero. A compiler
  that saw this as C++ would have worked the numbers out. At 0x11f5c the function saves EBX for nothing else.
- At most of the other places one of the operands is stored to a stack slot and read back at once, although the
  register still holds it. That is how the operands of an assembly block are passed.

Nine spellings were tried: `memset` with a signed and an unsigned count, two calls of `memset`, five pairs of
loops over words and bytes, and a loop followed by `memset`. Each stood alone, in a caller, in a member function
and twice in one function. The core came from none of them. No compiled function had the mask directly in
front of `rep stosd`.

### appCycles

`rdtsc` behind a test of `GTimestamp`, with `QueryPerformanceCounter` on the other branch. The two branches meet
with `jmp` over the two bytes of `rdtsc`, at 0x7e68, 0x80f8, 0x5e031, 0x5e31b, 0x9697d, 0x9a291 and 0x9a3fc.
The table counts this shape. The Campaign reads the counter too, without the branch.
The function also stands on its own at 0x4000. At 0x5e031 and 0x9a291 the result is overwritten at once. The
instruction is still there: the optimiser does not remove assembly.

`__rdtsc` was declared and named in `#pragma intrinsic`. All of the compilers call it as an ordinary function, and
no C++ front end holds that name. (`rdtsc` stands in the back ends, among the mnemonics of the inline assembler.)

### RoundToInt

`fld value / mov edx, result / frndint / fistp dword ptr [edx]`, nine times in the two functions that sort the
triangles of a static mesh (0x14b3e0 and 0x14c520), and six times in the editor's copies. The address of
the result is that of a local. It is still stored to a stack slot and read back: `lea eax, [esp + 18h] / mov
[esp + 34h], eax / fld value / mov edx, [esp + 34h]` at 0x14c727.

The compilers do emit `frndint`, inside their expansions of `exp` and `pow`, where `fxch`, `fsub` and `f2xm1`
follow it. Casts, `floor`, `ceil`, `fmod`, `exp` and `pow` gave no `frndint` in front of `fistp`. With `/QIfist`
the 13.10 compiler gives `fistp` for a cast, without `frndint`. The name is invented.

### ASMTransformPoint and ASMTransformVector

The two x87 blocks that take a point or a direction into a coordinate system. The first is 99 bytes long and the
second 87. Both exist on their own, at 0x40a30 and 0x40ab0 and expanded in callers. Three instructions in front
of each copy load ESI, EDX and EDI from stack slots.

The blocks are equal to the last byte in all three programs. Two compilers and three sets of switches cannot
agree on a schedule of more than thirty instructions with their `fxch` pairs at 126 places. Four spellings of each
function gave neither the blocks nor their first twelve bytes.

### appFastSqrt and appFastInvSqrt

Square root and inverse square root from tables. `appFastSqrt` stands on its own at 0x11e890 and expanded twice
in 0x11f1d0, which also calls it four times. `appFastInvSqrt` stands on its own at 0x11e860, and 0x11f1d0 calls it
once (0x1210b0). Versus expands it nowhere. The Campaign has it on its own (0x214f60) and expanded (0x2163fd).

Both load the same stack slot twice, use EBX while ECX and EDX are free, store the result back into the
argument's slot and load it from there. In the copies of their own that costs a `push ebx` and a `pop ebx` which
no compiler needs. Three spellings of the first and two of the second gave neither block. The mask was never
applied in EBX.

### SinCos

`mov eax, sine / mov edx, cosine / fld angle / fsincos / fstp [edx] / fstp [eax]`, at nine places in the scalar
rotation functions of the D3DX library (`d3dxmath.obj`). The compilers emit `fsin` and `fcos`. Six
spellings, all with the intrinsics on, gave no `fsincos`. The name is invented.

## Assembly that is not on the list

| place | why |
| --- | --- |
| `versus/lib/d3dx/x3d_math.cpp`, `versus/lib/d3dx/x3d_matrix_transformation.cpp`, `versus/lib/d3dx/x3d_quaternion_squad_setup.cpp`, `versus/lib/d3dx/x3d_helpers.cpp` | 3DNow! routines: `naked` functions, or functions whose main body is assembly |
| `versus/lib/d3dx/x86_matrix_multiply.cpp`, `versus/lib/d3dx/x86_math.cpp`, `versus/lib/d3dx/x86_vec3_normalize.cpp`, `versus/lib/d3dx/coordinate_transform.cpp`, `versus/lib/d3dx/box_filter_mmx.cpp` | the main body is hand-scheduled assembly |
| `versus/lib/d3dx/get_feature_flags.cpp`, `versus/lib/d3dx/intel_sse_processor.cpp` | `cpuid` blocks written into the function itself, with no helper behind them |
| `appSeconds` in `versus/core/app_clock.cpp`, `versus/core/app_platform_init.cpp` | `rdtsc` blocks written into the function itself. They store both halves, `appSeconds` the low one first and `appPlatformInit` the high one first: they are not two copies of one helper |
| `appCycles` at 0x4000, `appMemzero` at 0x42a0 | the unit is the helper |
| the empty `__asm` block in `versus/render/light_map_update.cpp` | marked `FAKEMATCH`: it steers the compiler |
| `vorbis_ftoi` in `campaign/lib/vorbis/os.h` | `fld / fistp` is also what 13.10 makes of a cast with `/QIfist`: the bytes prove nothing |

The breakpoints in `UD3DRenderDevice::SetRes` (0x5c330) were `__asm int 3`. The intrinsic `__debugbreak` of 13.00
gives the same bytes. That source holds no assembly now.
