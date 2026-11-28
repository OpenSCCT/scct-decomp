# Steam Versus spectator HUD resource setup

The `P_SpectatorMode` constructor installs the vtable at VA `0x10be0e98`.
Slot 6 names the resource initializer at VA `0x10b2e460`. It binds the
`A_Spectator` and `A_PCConnectedPlayers` areas and their child resources
from the shipped `Hud.mgm`. Its final call reaches the implementation in
the immediate base `MgmHudPage` table. The tutorial branch uses the same
`CurLevelIsTutorial` event as the EndGame HUD. The serialized
`PlayerReplicationInfo` properties identify `iTipNumber` at offset `0x3f0`.

VC7.0 13.00.9466 with `/O2 /Gy /GF-` reproduces the 1,593 executable bytes
and the following seven alignment NOPs. The verifier checks all 56 private
strings as complete writable retail objects. In particular, the nine
separate empty TCHAR literals retain their own addresses and terminators.
