# Merc backpack HUD update

Steam 252084 Versus places this P_HudDEF method at 0x10B28BC0. Slot 39 of the table at 0x10BE0D48 contains its entry address. Its last instruction returns at 0x10B2A932, followed by thirteen alignment NOPs. The method name describes its observed behavior.

## Compiler evidence

Microsoft C/C++ 13.00.9466 with speed optimization, C++ unwind handling and string pooling disabled reproduces all 7,539 function bytes. COFF retains 113 separate string literals. All 383 relocations are accounted for, including references to the complete HUD widget names and charge formats. The thirteen alignment bytes agree separately.

| Compiler | Options | Body size | First differing byte outside relocations |
| --- | --- | ---: | --- |
| 13.00.9466 | /O2 /GX /GF- | 7,539 | All bytes agree |
| 13.00.9466 | /O1 /GX /GF- | 6,589 | +0x0 |
| 13.00.9466 | /O2 /GF- | 7,298 | +0x0 |
| 13.00.9466 | /O2 /GX /GF | 7,539 | +0x130E |
| 13.10.3052 | /O2 /GX /GF- | 7,547 | +0x26 |

## Retail references

The two class tests reference the registered SBase.SBackPackInteraction and SBase.SGadBackPack objects. A usable, focused interaction reads the mate at +0x364 and compares the first backpack owner at +0xB38 with the local pawn to select the appropriate four charge fields. Opening the selected backpack fills the two teammates' icon slots from team inventory class defaults. A gadget ID of -1 suppresses the corresponding show call. The self panel and the two friend panels read the team's gadget count for their four layouts.

The two inlined child lookup overloads convert each name to its MGM ID and call the child-list search at 0x10BA4B70. The material lookup reaches the Options package search at 0x10BA52D0. The independent lookup, FString formatting, assignment and destruction units identify those callees. The retail C++ exception handler at 0x10BC38A8 uses a 17-entry unwind table. Each state returns to -1 and its cleanup destroys the same stack temporary at EBP-0x18 through FString::~FString at 0x109048B0.
