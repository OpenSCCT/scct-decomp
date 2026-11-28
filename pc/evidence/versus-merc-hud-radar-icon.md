# Mercenary HUD radar icon selection

The Merc HUD vtable entry at 0x10BE0DAC selects 0x10B278B0. Its three cases
pass the teammate, enemy or alarm icon set to the common position method in
slot 24. The initializer binds the three heights and the directional arrow
used for enemies and alarms. Teammates have two slots and use only heights.
The caller ignores entries beyond each set's capacity.

Visual C++ 13.00.9466 with /O2 /Gy reproduces all 356 function bytes and the
twelve alignment NOPs before the next virtual method. The /O1 control emits
290 bytes. Visual C++ 13.10.3052 with /O2 emits the same 356 instruction bytes
in a contribution with no trailing padding. The shared FVector component-copy
constructor also appears in the Spy HUD's counterpart.
