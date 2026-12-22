# Versus code built with Visual C++ 6

2026-12-22. This note supports `recipe_evidence` for byte-exact Versus units recorded with VC6, inside the
three address blocks below. `AGENTS.md`, "Ruling, 2026-12-22", records the decision to count them.

## What the program's build record says

The linker writes a Rich header: one entry per compiler or tool build, with the number of objects it made.
The Versus header lists these VC6-era compiler entries:

| product | build | objects |
| --- | ---: | ---: |
| `0x0031` | 9044 | 71 |
| `0x000b` | 8799 | 1 |

Every object file carries the same stamp in its `@comp.id` symbol. A C++ file compiled with the recorded VC6
toolset is stamped product `0x0031`, build 9044. A C file is stamped `0x0030`, build 9044. That is the VC6
compiler with the back end of its Processor Pack:

| file | SHA-256 |
| --- | --- |
| `cl.exe` | `1bf99f206271ecdbd13da2829192ea2c02e2a44c740b8d72935d5d9cb753b156` |
| `c1xx.dll` | `ab4610ad56f7278a9c89d055e4189bd8037c7340a21bac5434fe24c7d5a7526d` |
| `c2.dll` | `6c8e3988a5ccd69a9f9829b5c7512848d71c018b8d24be3928d7b00b5f79f231` |

So 71 C++ objects in the program carry exactly the stamp this toolset writes.

[versus-recorded-recipe.md](versus-recorded-recipe.md) says the header lists one VC6 object, build 8799. It
overlooked the 71. That file is left as it was, because the receipts of thousands of units bind its hash.

## Where that code is

Each of the 447 VC6 units at or after `0x235840` (83,060 bytes) was compiled with VC6, 13.00.9466 and
13.10.3052, using the same source and switches. The function's code was compared with retail. Only the four-byte
fields the object relocates were masked. [versus-vc6-controls.tsv](versus-vc6-controls.tsv) has every row.

| block (file offsets) | what it holds | units | both newer compilers differ | a newer compiler also matches | undecided |
| --- | --- | ---: | ---: | ---: | ---: |
| `0x235840`-`0x2768d0` | ubi.com online library | 278 (35,090 bytes) | 211 (31,554) | 66 (3,510) | 1 (26) |
| `0x299230`-`0x29e8c0` | triangle strip code | 53 (17,449) | 40 (10,721) | 1 (17) | 12 (6,711) |
| `0x2b9a80`-`0x2c34d0` | server query, ubi.com connection and message log code | 116 (30,521) | 97 (28,911) | 8 (307) | 11 (1,303) |

"Undecided" means a newer compiler did not accept the source, or its object lacked the function. It is not
counted as a difference. VC6 matched 444 of the 447 in this simple comparison. The other three carry a switch
table after their code, which it does not model. The byte gate does, and they pass it.

## The blocks are not pure

The reverse control took the 365 units inside the blocks that are recorded with 13.00.9466 or 13.10.3052 and
compiled them with VC6. It reproduced 355 (5,732 bytes), nearly all of them very short. It did not reproduce
ten, and one of those matters: the 7,436-byte SHA-1 transform at `0x265a00`, exact with 13.00.9466. At least
one object in the ubi.com block was therefore built with VC7.0. An address in a block does not prove VC6.

## What is established for a unit that cites this note

- The byte gate rebuilt it from its committed inputs with the recorded VC6 toolset, and every byte equals retail.
- The Rich header names that exact compiler and back end for 71 objects.
- It lies in a block where most of the VC6 units' code comes out differently with both newer compilers.

## What is not established

- That VC6 built this particular function, when the table says a newer compiler also reproduces it or was not
  compared.
- That no other source would match with a newer compiler. The controls hold the source fixed.
- That each recorded switch is required.
- That the original was C. The header lists no VC6 C object (`0x0030`), so a unit written in C here stands in
  for C++ source.
- Which code came from the single build 8799 object.

## Units left out

- VC6 units outside the three blocks stay candidates. At the time of writing that is one six-byte function,
  `0x112940`.
- Units recorded with MSVC 19.x, and `ORIGINAL-ASM` units.
