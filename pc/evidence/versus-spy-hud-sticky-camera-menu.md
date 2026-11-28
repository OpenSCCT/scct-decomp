# Spy HUD sticky-camera menu

The P_HudATT vtable entry at 0x10be0e80 points to 0x10b2d1c0. Its owner initializes the sticky camera area, three text children and PC button image in SpyHud::InitResources. SBase property exports place SPlayerController.SBPawn at 0x774 and SBasePawn.UsedObject and SelectedGadget at 0x604 and 0xa90. SGadStickyCam exposes TextMenu[3] at 0x358, iCurrentSelectedMenu at 0x37c, and iCanUse[2] at 0x384. Retail reads iCanUse[i] before checking whether the index is the final menu item. The native code exempts that item from the disabled color.

The class test compares the gadget's class with the registered sticky-camera class, then tests the class prime product at 0x110 modulo the base's prime at 0x10c. This is the same native type check used by AProjectile::execNativeTouch. The code copies both MGM positions, sets the button's horizontal coordinate and highlights the selected text. Its last instruction is RET at 0x10b2d316 before nine NOPs.

VC7.0 13.00.9466 /O2 /Gy generates the 343 instruction bytes plus those nine NOPs in one 352-byte section. VC7.1 13.10.3052 /O2 /Gy produces 341 instruction bytes and omits the two-byte TEST of the normalized prime-check result. With either compiler /O1 keeps the type check out of line and produces 305 bytes. /Od produces 403. The receipt excludes alignment.
