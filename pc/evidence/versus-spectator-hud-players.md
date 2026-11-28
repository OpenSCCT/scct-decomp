# Steam Versus spectator scoreboard update

Slot 15 of the SpectatorHudPage vtable at VA `0x10be0e98` points to
`0x10b2eaa0`. The function ends at `0x10b2eeaa` and occupies 1,034 bytes.
The page's resource initializer identifies the connected-players area and
its four name, objective, life and icon rows. The update reads the
reflected `SHud::bShowConnectedPlayers` bit (+0x894, mask 0x400) and
walks `GameReplicationInfo::PRIArray` (+0x3ac). It processes spies,
mercenaries and spectators in three passes. TeamIndex, NumLives,
iNbObjectivesTaken, Kills and the spectator flags agree with the
Versus script property layout. The unlimited-life label uses the
registered `Inifite_Short` spelling at name index 20093.

Microsoft C/C++ 13.00.9466, present in the retail image's compiler
records, reproduces every instruction with `/O2 /Gy /GF /GL`. The
7.00.9466 linker expands the shared one-argument MGM localization helper
in both team passes. The match checks 23 address fields, including the
two bytes of the pooled read-only empty player name. The executable
also rebuilds with `/Ox`. The 13.10.3052 control produces the same
instructions with both speed optimization settings. Both compilers
produce different instruction sequences with `/O1`. These tests support
the speed-optimized recipe while leaving the original compiler build
for this function unresolved.

The VC7.0 /O2 /Gy /GF control without /GL emits a 992-byte section and
calls localization out of line. The retail body is 1,034 bytes and
expands that helper at both sites.
