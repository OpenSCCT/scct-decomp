# Steam Versus audio statistics registration

This note is the `recipe_evidence` basis for the unit `versus-audio-stats-init`
(967 bytes at file offset `0x207730`, VA `0x10b07730`).

The function tests `GStats.Registered[STATSTYPE_Audio]` (VA `0x10cbf668`). When
it is set, it copies the index of every entry of `GStats.Stats[STATSTYPE_Audio]`
into its receiver. Otherwise it calls `FStats::RegisterStats` (VA `0x109cdef0`)
twelve times with the section `Audio` and the descriptions `PlaySound` (twice),
`Occlusion` (twice), `Update`, `Streaming`, `Streaming HD`, `Regular`,
`StoppedSounds`, `CurrentMusicId`, `KB Data` and `KB Static Buffers`, and sets
the flag. `FStats`, `GStats` and `RegisterStats` are the declarations of the
matched unit `versus-engine-stats-init`. The class name `FAudioStats` and the
method name `Init` are invented after that unit.

## What was tested

Each row is one compile of `src/versus/sound/audio_stats.cpp`, compared with the
retail bytes outside relocation fields.

| Compiler | Switches | Result |
| --- | --- | --- |
| 13.00.9466 | `/O2 /Gy /GX /GF-` | 967 of 967 bytes; the gate passes |
| 13.00.9466 | `/Ox /Gy /GX` | 967 of 967 bytes |
| 13.00.9466 | `/O2 /Gy /GX` | the twelve `Audio` literals become one pooled object; retail has twelve |
| 13.00.9466 | `/O2 /Gy /GF-` | 672 bytes: no exception frame |
| 13.00.9466 | `/O2 /Oy- /Gy /GX /GF-` | 928 bytes |
| 13.00.9466 | `/O1 /Gy /GX /GF-` | 838 bytes |
| 13.10.3052 | `/O2 /Gy /GX /GF-` | 967 of 967 code bytes; the gate fails |

The verifier checks all 24 literals as complete private string objects.
13.00.9466 emits them in writable data (`.data`), and retail holds them in
writable data from VA `0x10c43570`, each `Audio` at its own address.
13.10.3052 emits the same literals in read-only data (`.rdata`), so the
verifier rejects that build with "constant lies outside a file-backed
read-only data section". The placement of the literals is what tells the two
compilers apart here: the code bytes alone do not.

## Limits

`/O2 /GF-` and `/Ox` give the same bytes for this function, because `/Ox` does
not pool strings. The unit records `/O2 /Gy /GX /GF-`, the spelling the other
Versus units with unpooled literals use; which of the two the original command
line had is not established.
