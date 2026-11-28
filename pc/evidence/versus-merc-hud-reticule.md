# MercHud::UpdateReticule

Slot 35 of the mercenary HUD vtable at 0x10BE0D48 points to 0x10B28550. Its 439 instructions occupy file offsets 0x228550 through 0x228BB2 inclusive. Every branch stays inside that interval. The final instruction is RET. Thirteen NOPs separate it from the next entry at 0x10B28BC0.

The method chooses the Uzi, shotgun or default reticle from the MGM package, centers its page child on SHud.SpotReticule, sets the hit color and weapon-dispersion frame, shows six directional sound warnings and updates the timed SHud.ReticuleMessage. The SBase property layouts and native accessors agree on the torche laser's in-use bit, the weapon dispersion bounds, the HUD message fields and the level clock used by those decisions.

## Compiler controls

The Versus Rich header identifies Visual C++ 13.00.9466. That compiler reproduces the 1,635 function bytes and the thirteen following NOPs with speed optimization and synchronous C++ exception handling. The receipt covers the function bytes. The controls below used the same source and header definitions.

| x86 compiler and switches | Result |
| --- | --- |
| VC7.0 /O2 /Gy /EHs /GF- | All 439 instructions and the 13 alignment NOPs |
| VC7.0 /Ox /Gy /EHs /GF- | Same instruction and alignment sequences |
| VC7.0 /O1 /Gy /EHs /GF- | 413 instructions |
| VC7.0 /O2 /Gy /GX /GF- | 437 instructions with different exception-state stores |
| VC7.0 /O2 /Gy /EHs /G5 /GF- | Different scheduling |
| VC7.0 /O2 /Gy /EHs /Oy- /GF- | 453 instructions |
| VC7.1 13.10.3052 /O2 /Gy /EHs /GF- | Same 439 instructions with no trailing COFF alignment bytes |

Using /GF merges each repeated literal. With /GF-, the two Reticule names, two one-byte empty strings and two space strings have distinct addresses, as they do in retail. The ordinary VC7.0 object and the LTCG link produce the same method body. The receipt uses the linked image to check all nine writable strings, including the empty strings packed at 0x10C74DD6 and 0x10C74DD7. It also checks the separate read-only UTF-16 empty string and the floating-point constants.

## Exception handler

The retail handler at 0x10BC3810 loads the function information at 0x10C138D0 and jumps to the __CxxFrameHandler thunk at 0x10B83A54. The function information has magic 0x19930520, four unwind states and no catch handlers. All four states have parent -1. The cleanup thunks at 0x10BC37F0, 0x10BC37F8 and 0x10BC3800 destroy the FString at EBP-0x24. The thunk at 0x10BC3808 destroys the FString at EBP-0x18. All four jump to the same FString destructor at 0x109048B0. The rebuilt handler has the same state table, frame displacements and destructor calls.
