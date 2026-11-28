# Versus MGM equipment settings

Slots 12 and 13 of the MGM game-screen tables, including the Spy HUD at 0x10be0e00, point to 0x10b2f620 and 0x10b2f9f0. They transfer thirteen named availability bits between the global lobby settings and AGameReplicationInfo. The assignments in each direction repeatedly call the MGM viewport accessor and follow the two fields used by the consecutive retail accessors GetMgmPlayerController at 0x10b2f5e0 and GetMgmGameReplicationInfo at 0x10b2f5f0.

Each team pointer is checked against the registered SBase.STeamInfo class object at 0x10ca18a0. The serialized STeamInfo class properties identify bDisallowedInv as a byte at 0x360 and iNBGadgets as an int at 0x370. The first two lobby bytes at 0x5c and 0x5d hold the teams' disallowed inventory values and the next two hold their gadget counts.

| Compiler and options | ApplyPlayerSettings section | ReadPlayerSettings section |
| --- | ---: | ---: |
| VC7.0 13.00.9466 /O2 /Gy | 976 | 928 |
| VC7.1 13.10.3052 /O2 /Gy | 975 | 921 |
| VC7.0 or VC7.1 /O1 /Gy | 589 | 589 |
| VC7.0 or VC7.1 /Od /Gy | 831 | 856 |

Both /O2 builds reproduce all 975 and 921 instruction bytes, with the viewport, global context and static class references independently relocated. Retail has one 0x90 byte before 0x10b2f9f0 and seven before the next function at 0x10b2fd90. VC7.0 includes this NOP padding in both complete COFF sections. VC7.1 ends both sections at RET. The original-linker control in versus-mgm-screen-listener.md shows the distinct 0xcc fill that occurs between VC7.1 functions. The /O1 objects retain calls to GetMgmGameReplicationInfo and the /Od objects use stack frames and call the accessors individually. The four neighboring source functions build with one /O2 /Gy recipe.
