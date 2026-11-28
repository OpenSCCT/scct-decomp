# Mercenary HUD mine choices

MercHud vtable slot 32 at 0x10BE0DC8 points to 0x10B27770. Slot 6 fills five
MGM text labels in A_InteractionMine and saves its button image keyframe.
The SBase property table identifies SPlayerController.SBPawn at +0x774 and
SBasePawn.SelectedGadget at +0xA90. SGadMultiMinesLauncher places NbIT at
+0x350, MineName[5] at +0x37C, CanUse[5] at +0x3E8 and iCurrentMineType at
+0x408. The menu greys out unavailable choices and moves the button image
alongside the selected label.

The text keyframe vtable at 0x10BF150C inherits the rectangular keyframe
position methods at 0x10B9FF30 and 0x10B9FF50. Its interpolation method at
0x10BAB0E0 calls the rectangular base method and interpolates the color at +0x14.

Microsoft C++ 13.00.9466 with /O2 /Gy reproduces all 309 function bytes, its
empty UTF-16 string reference and the eleven trailing NOPs. The /O1 control
produces a 279-byte contribution and differs at 261 instruction bytes outside
relocations. Microsoft C++ 13.10.3052 with /O2 /Gy emits a 309-byte contribution
without the trailing padding. The adjacent alert and two Merc HUD effects also
reproduce the VC7.0 aligned contributions.
