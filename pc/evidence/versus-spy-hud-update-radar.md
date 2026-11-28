# Spy HUD radar update

The pointer at VA 0x10BE0E5C selects `SpyHud::UpdateRadar` in vtable slot 23. Its code starts at 0x10B2D410 and ends with the return at 0x10B2D79B. Four bytes of 0x90 align the following entry at 0x10B2D7A0. The function receipt covers 908 bytes.

The radar visits the level pawn array at +0x5C and supplies each selected actor’s location by value to Spy HUD slot 25 at VA 0x10B2D320. It clears unused MGM teammate and enemy indicators, shows the compass when a marker or heart/radar trap requires it, and rotates the image to the owner’s heading. The named MGM area calls independently match at 0x10BA4980, 0x10BA4A20 and 0x10BA49E0.

SBase.u’s SBasePawn field order places the float properties `fTimeSpy`, `TimeSpyBullet` and `iTeamSpying` after `ClientSmoothFlags`. The last occupies +0xAA8. Two consecutive booleans, `bSpyBulletOn` and `bDetectedByHBS`, follow the last bits of the preceding word and occupy the low two bits at +0xAF4. The updater tests these flags separately and clears the detection bit after use. The same angle reduction, cosine and signed square-root calculation occurs in the matched FCoords axis rotation at 0x10950920. Each of the ten binary32 linker referents was checked against the retail float bits.

## Compiler evidence

The Versus executable’s Rich header lists VC7.0 13.00.9466. Compiling the source with this x86 compiler and `/O2 /Gy` reproduces all 908 bytes and the four following alignment bytes. VC7.1 13.10.3052 with the same optimization emits different instruction scheduling. VC7.0 with `/O1` emits calls to the sign helper, while adding `/G5` to `/O2` changes instruction scheduling. Enabling C++ exception handling leaves this body identical.
