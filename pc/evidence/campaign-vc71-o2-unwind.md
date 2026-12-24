# Campaign compiler and switches: VC7.1, `/O2 /GX`

2026-12-24. This note supports `recipe_evidence` for nine Campaign units (2,934 bytes) of the engine's core and window code. They are built with
Microsoft C/C++ 13.10.3052 and `/O2 /GX /Gy`, one of them with `/GS` as well. They hold local objects or members with destructors.

`0xb5f0`, `0xba70`, `0x17970`, `0x18090`, `0x181b0` (with `/GS`), `0x19210`, `0x1a340`, `0x1d0b0`, `0x1f080`

## Compiler

The compiler is the one of [campaign-vc71-o2.md](campaign-vc71-o2.md): 13.10.3077 in the original, 13.10.3052 here, with the same code. The
evidence and the limit of that note apply. The units lie among functions which that note covers.

## Switches the retail code requires

**Exception handling.** Each of the nine functions registers a frame handler in `fs:[0]` and counts its state in a local variable, so that a thrown
exception destroys its objects. None has a `try` block. The compiler emits such a frame only with an exception switch.

Twenty units (7,828 bytes) that no plain `/O2`, `/O2 /GS` or `/O2 /EHa` build gave were rebuilt under each alternative. The nine are among them. `/GS` and `/Ob1` stayed as
recorded in every row.

| switches | units identical | bytes identical |
| --- | ---: | ---: |
| as recorded, with `/GX` | 20 of 20 | 7,828 of 7,828 |
| without `/GX` | 1 | 108 |
| `/EHa` for `/GX` | 1 | 108 |
| `/EHs` for `/GX` | 20 | 7,828 |
| `/Ox` for `/O2` | 19 | 6,153 |
| `/O1` for `/O2` | 0 | 0 |
| `/Od` for `/O2` | 0 | 0 |
| with `/Oy-` | 4 | 3,761 |

The unit that needs no `/GX` is not one of the nine.

- **An exception switch is established** for the nine by their frames.
- **Synchronous handling** follows from the present sources: `/EHa` gives other code from them. These units do not tell `/GX` from `/EHs`. The evidence records `/GX`.
- **`/O2`** holds for the same reasons as in the `/O2` note.
- **`/GS`** in `0x181b0`: the function copies the security cookie and calls `__security_check_cookie`, as [campaign-vc71-o2-gs.md](campaign-vc71-o2-gs.md) describes.
- **`/Gy`** is packaging, as in the `/O2` note, and is not recorded.

## Units left out

- `0xc960`, `0xead0`, `0x174b0`, `0x174d0`, `0x19bd0` and `0x17330` have no frame. The first five keep a state store that `/GX` leaves behind. A `volatile` local gives the bytes of `0x174b0`
  without `/GX`, so the switch is likely there and not shown.
- `0xe010` has a `try` block. It makes a frame even without `/GX`.
- `0x17040`, `0x17590`, `0x19010` and `0x1f900` have frames and need `/Ob1` as well. Nothing shows that the original had `/Ob1`.

A unit recorded later does not cite this note. Its frame would have to be read first.

## Second reviewer

A second reviewer read the retail code of all twenty units without this text. It found the frames in 13 of them and named the others as not shown. The list above follows it.
