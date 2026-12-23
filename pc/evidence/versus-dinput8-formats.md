# DirectInput object tables in the Versus code section

This note is the `recipe_evidence` basis for two units that hold data and no code:

| File offset | Bytes | Table | Library object |
| --- | ---: | --- | --- |
| `0x2986d0` | 176 | `c_rgodfDIMouse2`, 11 entries | `dilib5.obj` of `dinput8.lib` |
| `0x298780` | 2,624 | `c_rgodfDIJoy2`, 164 entries | `dilib4.obj` of `dinput8.lib` |

## What they are

Each table lists the controls of a DirectInput device and the place of each one's value in the device's
state. Entries are 16 bytes: a pointer to a GUID, an offset, a type and flags. The tables stand in `.text`,
between two runs of import jumps. Nothing runs them. `.rdata` holds the two formats that point to them,
at `0x2eeaec` (11 objects, 20 bytes of state, relative axes) and at `0x2eecf4` (164 objects, 272 bytes of
state, absolute axes). `UWindowsViewport`'s constructor passes these to `SetDataFormat` for the mouse and
the joystick.

## Where the names come from

The x86 `dinput8.lib` of the Windows SDK 10.0.22621.0 (SHA-256
`6cefca24e9c99d8df065c9d4aeffd6b80c0049b8be2634ed36850c9245084339`) still has the objects `dilib1.obj` to
`dilib5.obj`. The contents of `_c_rgodfDIMouse2` in `dilib5.obj` equal the 176 retail bytes, and those of
`_c_rgodfDIJoy2` in `dilib4.obj` equal the 2,624 retail bytes, except for the 3 and 36 pointers that the
linker fills in. Each pointer's relocation names a GUID, and retail has that GUID's value at the address
where the retail pointer leads. `dxguid.lib` of the same SDK gives the values. `dilib1.obj` and `dilib3.obj`
hold shorter tables for the plain mouse and joystick, and their formats have other sizes and counts. Only
symbol names and bytes of these library files were read, no header and no source.

The names of the structures, their members and the flags are the public ones of the DirectInput 8 interface.
The values are retail's. Retail gives the sliders of the velocity, acceleration and force groups the offsets
24 and 28 of the position sliders, and so does the library.

## The section

The SDK's present library keeps the tables in `.data`, as objects that may be written. Retail has them in
`.text`, so the library that the game linked placed them there. The source says so with `#pragma data_seg(".text")`.
How the library's own source put it is not known.

## What a unit proves

The record uses the linked form (`ltcg_link`), because the verifier's object form accepts a symbol of
function type only. The link has one object, the format as its root and a stub for each GUID. It proves every
byte of the table, and that each pointer refers to the GUID that the source names. `rebuilt_symbol` is
the table's name in the source. The table is a static object, so the object file does not list that name.

## What it does not prove

- Anything about a compiler or its switches. An initialized table has the same bytes under 12.00.8804,
  the plain VC6 back end, 13.00.9466 and 13.10.3052, which was tried for both tables. The record names
  13.00.9466 because its linker is 7.00.9466, and it lists no flags.
- That the game's authors wrote this. It is Microsoft library data, linked from `dinput8.lib`.
