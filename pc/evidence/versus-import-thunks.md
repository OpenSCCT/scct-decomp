# Import thunks in the Versus executable

This note is the `recipe_evidence` basis for units with an `import_thunk` record: 111 pieces of six
bytes, `jmp dword ptr [import slot]`, 666 bytes together.

## What they are

No compiler wrote them. When code calls a function that a DLL exports and its declaration has no
`__declspec(dllimport)`, the object refers to the plain function name. The linker finds that name in an
import library and adds the jump. A table that needs the address of an imported virtual function at
link time gets the address of such a jump too. The jumps therefore stand between the objects' code,
back to back, without alignment.

## The experiment

`LINK.EXE` 7.00.9466, the version that the Versus header records, wrote the same six bytes for a call to
`send` with each of three import libraries: one that it made itself from a module-definition file, the
`WS2_32.LIB` of Visual C++ 6 and the one of the Windows 10 SDK. The library members hold the function's
name, the DLL's name, the ordinal and the kind of name only. The member that the 7.00 librarian makes
for `send@16 @19 NONAME` holds what the one in the Visual C++ 6 library holds. So a committed
module-definition file is enough, and no library file is an input. A system DLL exports
`DirectDrawCreate` without decoration. The librarian makes that kind of member when it is also given an
object that defines `_DirectDrawCreate@12`, as the DLL's own build does.

## What a unit proves

[link_import_thunk.py](../../tools/link_import_thunk.py) states the checks. The source's object refers to
the function as an undefined external and never names the import slot, so the jump is the linker's. The
linked image holds one jump through the slot of that DLL and that name or ordinal. The address in the
result is the one slot that retail's import directory binds to the same DLL and the same name or ordinal.

## What it does not prove

- Which of retail's callers needed the jump. The calls in the `versus_import_*.cpp` files are scaffolding
  with invented arguments, except in `versus/magma/interface/string_buffer.cpp`, whose string buffer is retail's own
  class: retail's table at VA `0x10c032a0` holds the seven jumps.
- The names of imports by ordinal (22 of WS2_32.dll, 3 of DSOUND.dll). They come from the import library
  of Visual C++ 6 and, for `DirectSoundCreate8` and `DirectSoundCaptureCreate8`, from the DLL's export table.
- Anything about a compiler or its switches. The record names 13.00.9466 because its toolset has the
  7.00.9466 linker, and it lists no flags.
