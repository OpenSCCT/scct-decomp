# Steam Versus player HUD updates: compiler and switches

This note is the `recipe_evidence` basis for six player HUD methods of Steam 252084 Versus:
the three in the table below, and three more under "Section padding". The method names describe observed behaviour, as their unit records say.

| Unit | VA | Bytes |
| --- | --- | ---: |
| `versus-player-hud-update-clock` | `0x10b30540` | 237 |
| `versus-player-hud-update-hack-timer` | `0x10b30630` | 287 |
| `versus-player-hud-update-objective` | `0x10b30f30` | 724 |

## Experiment

Each unit was rebuilt from its own recorded inputs under each compiler and switch set below. The
function section was then compared with the retail bytes at the unit's address. "Agrees" means
that every byte outside a relocation field is equal; the sizes are those of the compiled function
section, which for 13.00.9466 includes its alignment NOPs.

| Compiler | Switches | clock | hack timer | objective |
| --- | --- | --- | --- | --- |
| 13.00.9466 | `/O2 /Gy /GF-` | all bytes agree (240) | all bytes agree (288) | all bytes agree (736) |
| 13.00.9466 | `/O1 /Gy /GF-` | 210-byte section | 266-byte section | 563-byte section |
| 13.00.9466 | `/O2 /Gy` | code agrees, strings do not | code agrees, strings do not | code agrees, strings do not |
| 13.10.3052 | `/O2 /Gy /GF-` | first difference at +0x36 | first difference at +0x17 (289) | first difference at +0x14 (780) |

What this establishes:

- **13.00.9466.** VC7.1 13.10.3052, given the same build command and its own library headers,
  generates different code for all three. This is the condition that
  [versus-vc70-switches.md](versus-vc70-switches.md) sets for a normal 13.00.9466 object.
- **`/O2`.** Size optimisation produces a shorter function for all three.
- **`/GF-`.** With string pooling, which `/O2` enables, the code is the same but each literal
  becomes a pooled read-only object. The unit records bind every literal the functions use as a
  separate writable retail object (`coff_private_strings`), and only `/GF-` produces those.

`/Gy` packages each function in its own section and is not claimed.

## Section padding

Three more methods of the same HUD page were rebuilt the same way:
`versus-player-hud-update-alarm-timer` (229 bytes at `0x10b30750`),
`versus-player-hud-update-tutorial-message` (246 bytes at `0x10b31210`) and
`versus-player-hud-init-resources` (4,156 bytes at `0x10b318e0`). 13.00.9466 with
`/O2 /Gy /GF-` reproduces each of them. 13.10.3052 with the same command generates the same
code outside relocation fields, so the code alone does not name their compiler. The padding
does:

- 13.00.9466 pads each function section to 16 bytes with `0x90` itself. The unit records bind
  those bytes to retail (`coff_alignment`), and retail has `0x90` after all three functions.
- 13.10.3052 leaves the section unpadded, and LINK 7.00.9466, the linker the PE header names,
  fills the gap after an unpadded section with `0xCC`. A file of two small functions compiled
  with each compiler (`/O2 /Gy`) and linked with LINK 7.00.9466 (`/DLL /NOENTRY /OPT:REF`) shows
  ten `0x90` bytes after the first function of the 13.00.9466 object and ten `0xCC` bytes after
  the first function of the 13.10.3052 object.

The other rows of the experiment hold for these three as well. With `/O1` their sections are
199, 209 and 2,742 bytes. With string pooling the two update methods keep their code and lose
their separate writable literals, and the resource initializer becomes a 4,144-byte section.
