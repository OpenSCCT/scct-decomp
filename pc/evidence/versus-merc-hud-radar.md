# Mercenary HUD radar sweep

The Merc HUD vtable at 0x10BE0D48 points slot 23 to 0x10B27A20. The sweep
iterates ULevelBase.Pawns at +0x5C and calls the icon selector in slot 25.
The SBase property table identifies SBasePawn.SPawnType, bSpyBulletOn,
iTeamSpying and CarriedFlag. A moving flag carrier appears when its speed
exceeds 170. SHud supplies the local pawn, malfunction positions and
objective actors. The final loops hide the icons left over from the previous
sweep and rotate the compass image by the heading in degrees.

The heading uses Unreal rotation units with 65,536 per revolution. The sweep
uses the signed-square-root sine computation also present in FGlobalMath::SinCos.
The eleven read-only float referents agree with their IEEE-754 encodings,
including 1/32768, pi, 1/(2*pi), 2*pi, 180 and 1/pi. The CRT conversion
helper is at 0x10B83AA0 and the compass visibility call reaches
MgmArea::SetVisible at 0x10BA4980.

Visual C++ 13.00.9466 with /O2 /Gy produces all 1,179 function bytes and the
five trailing NOPs before the next method at 0x10B27EC0. Its /O1 control
emits a 1,002-byte contribution. Visual C++ 13.10.3052 with /O2 /Gy emits
the same 1,179-byte body without trailing NOPs.
