# Mercenary HUD alert

MercHud vtable slot 37 at 0x10BE0DDC points to 0x10B27710. The resource initializer in
slot 6 looks up the MGM area named A_MessageAlert and stores it at +0x2CDC. The alert
method checks the area's visibility byte, then calls the published MgmArea methods
SetVisible, SetTime and SetPlaying. Hiding the alert calls SetVisible with zero.

Microsoft C++ 13.00.9466 with /O2 /Gy reproduces the 82-byte body, the four call
displacements and the fourteen NOPs before the next vtable entry at 0x10B27770.
The VC7.0 size-optimized control changes 58 instruction bytes outside relocation fields.
VC7.1 13.10.3052 with /O2 reproduces the instructions but emits an 82-byte COFF
contribution without the trailing NOPs. The adjacent Merc HUD virtuals independently
identify the VC7.0 speed-optimized build in [the effects evidence](versus-merc-hud-effects.md).
