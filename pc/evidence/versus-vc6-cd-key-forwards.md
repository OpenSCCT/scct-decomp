# The three CD key forwards built with Visual C++ 6

2026-12-23. This note supports `recipe_evidence` for the functions at file offsets `0x2357b0`, `0x2357e0` and
`0x2357f0` of Versus, 13 bytes each. Their source is `versus/ubi/cd_key_forwards.cpp`.

They lie 0x90 bytes before the first block of [versus-vc6-9044.md](versus-vc6-9044.md), which starts at
`0x235840`, the lowest VC6 unit recorded when that note was written. The three were recorded later.

## What separates the compilers

Each function takes an `unsigned short` as its last argument and passes all of its arguments on to a function
of the same type. Retail loads the last argument into `eax`, stores it back into its own slot and jumps to the
other function: two instructions and a jump.

The same source, a free-standing copy with the arguments' types reduced to built-in ones, was compiled with
`/O2 /GX /Gz` and compared with retail at all three addresses:

| compiler | result at each address |
| --- | --- |
| 12.00.8804 with the Processor Pack back end (build 9044) | exact, 13 bytes |
| 12.00.8804 with its first back end | 28 or 33 bytes, no tail jump |
| 13.00.9466 | 5 bytes: the jump alone |
| 13.10.3052 | 5 bytes: the jump alone |

So of the compilers found in this program only the VC6 toolset that the other note names gives retail's code.
All three functions jump into the block of that note, to `0x235a40`, `0x235ac0` and `0x235b00`, where the
ubi.com library's CD key requests are.

## What is not established

- That the switches `/GX` and `/Gz` were on the original command line. `/Gz` stands for functions declared
  `__stdcall`, and `/GX` changes nothing in functions without objects to destroy.
- The names of the functions, which are invented.
- That every function between `0x2357b0` and `0x235840` was built with VC6. The two at `0x2357c0` and
  `0x2357d0` are single jumps that any of these compilers gives.
