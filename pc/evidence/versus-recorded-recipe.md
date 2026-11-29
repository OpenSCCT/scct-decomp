# Versus units counted on their recorded recipe

This note is the `recipe_evidence` basis for Steam 252084 Versus units whose recorded compiler
and switches rebuild every retail byte of the unit, where the bytes do not single out that
compiler or those switches among the period alternatives. It records an owner ruling, not a new
experiment.

## Ruling

2026-11-29, project owner: a byte-exact Versus unit counts as verified on its recorded recipe.
The stricter notes ([versus-vc70-switches.md](versus-vc70-switches.md) and
[versus-vc71-o2.md](versus-vc71-o2.md)) leave a unit a candidate when another period compiler or
another switch set also reproduces it. The owner judged that standard too strict for the
published byte-match percentage. `AGENTS.md`, "Rule changes", records the ruling.

## What is established for a unit that cites this note

- The verifier rebuilt the unit from its committed inputs with the recorded compiler and command,
  and every byte equals retail. That is the unit's `match` receipt.
- The recorded compiler belongs to one of the two compiler families that the Versus Rich header
  names for C and C++ objects: VC7.0 (13.00.9466, and the pre-release builds 9177 and 9178) and
  VC7.1 (13.10.3077, for which 13.10.3052 generates the same code; see
  [versus-vc71-o2.md](versus-vc71-o2.md)).

## What is not established

- Which of those compilers built the unit. A unit recorded with 13.10.3052 may also be
  reproduced by 13.00.9466, and the reverse.
- That every recorded switch is required. Switches outside the families of the stricter notes
  (`/Ob1`, `/O1`, `/G5`, `/G6`, `/Oi`, `/Od`, `/GF-` and others) are recorded because they
  reproduce the bytes. No experiment here rules out an alternative.

The `flags` field of each record lists the switches of its command other than `/nologo`, `/c`,
`/Gy`, the output name and include options. A unit that later qualifies under a stricter note
should cite that note instead.

## Units left out

- Units recorded with VC6 12.00.8804 or MSVC 19.x stay candidates. The Rich header lists one VC6
  object (build 8799) and no modern compiler, so for nearly all of those units the recorded
  compiler is a stand-in for another one.
- Units whose source is inline assembly for a routine that was written in assembly
  (`ORIGINAL-ASM`) are not counted: a compiler recipe says nothing about them.
