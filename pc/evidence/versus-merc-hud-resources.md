# Merc HUD resource initialization

Merc HUD vtable slot 6 at 0x10BE0D60 holds 0x10B2A9F0. This override initializes the named reticles for the mercenary weapons, resolves five mine labels, binds five alarm icons with their height and direction indicators, and initializes the local player's backpack and both teammates' backpacks. It finishes by clearing the screen state and calling the independently verified MgmPlayerHud::InitResources at 0x10B318E0. The RET at 0x10B2C42E completes the 6,719-byte function. The next method starts at 0x10B2C430 after one alignment NOP.

## Compiler evidence

The Versus Rich header identifies VC7.0 build 9466 and objects compiled for link-time code generation. Microsoft C++ 13.00.9466 and its corresponding LINK.EXE reproduce this function with /O2 /Gy /GX /GL /GF-. The verifier compiles the recovered FString destructor and MGM lookup sources and links actual implementations of the four lookup wrappers and the FString destructor. The two links described below use the same recovered operations.

* With /GL, the linker inlines the narrow-name and ID lookup overloads. It calls the public FString destructor for the reticle label and inlines the nested FString, TArray and FArray cleanup for the backpack labels. The first cleanup needs the public calling convention of the registered, independently matched destructor at 0x109048B0.
* Without /GL, the VC7.0 compiler leaves calls to the typed array destructor at backpack cleanup sites. Its normal object has a different length.
* /GX generates the native exception frame and its 40 unwind states. Both the rebuilt and retail frame-handler stubs load a VC7 FuncInfo with magic 0x19930520, 40 unwind states and no try blocks. Disabling /GX yields 6,182 bytes.
* /GF- gives each distinct source occurrence its retail object, including twelve separate narrow literals containing the character 0. Enabling /GF keeps the 6,719-byte length but collapses those twelve addresses to one. The immutable empty TCHAR string used by FString::operator* occupies its own retail address. The verifier checks the contents, terminators and addresses of all 102 writable string objects used by this method.

## Other referents

The `GetIcoGadgetInCurrentTeam` event wrapper at 0x10B2A940 sends the hardcoded FName 846431 through FindFunctionChecked and ProcessEvent. This explains the temporary FString returned to the material lookup loop. The profile is the first local property on SBase.SPersistentData. The two wide-string helpers tail-jump through the MSVCR70 imports wcscpy and _wcsicmp.

The relocation record covers 397 address operands. Its unexported string names describe the source literals and distinguish repeated occurrences in lookup order. The code compares each linked data address and its contents with the corresponding retail string object. MGM name conversion, package, child and material lookups, set-visible, set-playing, Unreal allocation, and the final base method retain independent retail callees.
