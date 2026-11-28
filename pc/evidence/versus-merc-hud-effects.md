# Merc HUD shutdown and perturbation updates

The vtable at VA 0x10BE0D48 identifies both methods. It shares its base HUD methods with the Spy HUD vtable. Its resource initializer in slot 6 resolves `MERC_reticule`, `A_Reticule` and `Move_Merc`, then calls `MgmPlayerHud::InitResources`. That initializer clears the two state bytes at +0x2C78 and +0x2C84 used by slots 33 and 34.

| Slot | Retail entry | Last instruction | Function bytes |
| --- | --- | --- | ---: |
| 33, shutdown | 0x10B2C430 | 0x10B2C5EC, RET | 445 |
| 34, perturbation | 0x10B2C5F0 | 0x10B2C754, RET | 357 |

The branch from 0x10B2C5B0 to 0x10B2C520 continues the shutdown loop. The compiler's alignment contributions also reproduce the three and eleven trailing NOPs respectively. The two receipts count only the function bodies.

## Compiler and switches

The Versus Rich header identifies Microsoft C++ 13.00.9466 among the retail compilers. With this compiler, both complete contributions match after compiling the ordinary C++ translation unit with `/O2 /Gy`. The compared controls used the same source and retail referents.

| Compiler and switches | Shutdown | Perturbation |
| --- | --- | --- |
| VC7.0 13.00.9466, /O2 /Gy | Exact | Exact |
| VC7.0 13.00.9466, /Ox /Gy | Exact | Exact |
| VC7.0 13.00.9466, /O1 /Gy | Different | Different |
| VC7.0 13.00.9466, /O2 /Gy /G5 | Different | Different |
| VC7.0 13.00.9466, /O2 /Gy /Oy- | Different | Different |
| VC7.1 13.10.3052, /O2 /Gy | Exact function bytes, no COFF trailing NOPs | Different |

The VC7.0 compiler emits the retail loop alignment and uses the audio subsystem already loaded by the null check for the final call in slot 34. VC7.1 reloads the engine and audio pointers from the controller and emits a longer final branch. The two standard speed-optimization spellings produce identical code here.

## Retail referents

Engine.u's HUD property chain places `TimetobeginPerturb` after `StrDistanceUnit` and `bPerturbation` through `bShutDown` in the first eight bits of the HUD flag word. SBase.u's SHud chain places `Snd_HudPerturbation` immediately after `Snd_Extinct_Splash` and `HudPerturbationLength` immediately before `HudShutDownLength`. Slot 34 uses the corresponding +0x418, +0x498, +0x57C and +0x790 offsets. It sends the registered FName 236962 (`StopHudPerturbation`) through UObject's FindFunctionChecked and ProcessEvent methods, and passes the same sound object to MgmScreen::PlaySound and UAudioSubsystem::StopSound. Slot 33 uses ULevel's double-precision TimeSeconds at +0x190. Both routines convert frame indices to MGM seconds using the same single-precision 0.001 constant as the nearby standalone MgmArea::SetFrame.

## Stick shock, extinguisher and movement

Merc HUD vtable slots 41, 42 and 43 point to 0x10B281C0, 0x10B282B0 and 0x10B283F0. The resource initializer binds both stick-shock areas, the extinguisher and the Merc movement indicator. The primary update calls these slots on the same page instance.

The SBasePawn property chain in the retail SBase.u places `bStickyShockedInTheHead` four bits after `bStickyShocking`. The method tests those two bits in the word at +0xAF0. The SHud property chain places `TimeStopProj` at +0x818 and `TimeSnowToStay` at +0x824, accounting for the five entries in `fTimeBloodSplash` and the eight in `Sfx_KillAfterTimeIsOver`. Its packed booleans start at +0x894. The extinguisher tests bits 1 and 2, `bProjection` and `bNeigeDisp`. Its expiration test compares the sum of the two integer fields to the level's double-precision clock. The movement indicator tests `APawn::bIsCrouched` and restarts its animation at frame 10 or 0.

VC7.0 13.00.9466 with either `/O2 /Gy` or `/Ox /Gy` reproduces the three complete contributions, respectively 240, 320 and 144 bytes. The size-optimized control emits 163, 258 and 107 bytes. Adding `/G5` changes all three instruction streams.

Merc and Spy share the CloseScreen entry at 0x10B270D0 in slot 7 of vtables 0x10BE0D48 and 0x10BE0E00. Both derived methods compile to the five-byte jump to the corresponding MgmPlayerHud slot at 0x10B30050. The verifier checks the eleven compiler-emitted alignment bytes against retail as well.

## EndGame and CloseScreen compiler controls

EndGame slot 5 at 0x10B26CE0 yields 608 exact bytes with VC7.0 13.00.9466 and either `/O2 /Gy` or `/Ox /Gy`. The same compiler with `/O1 /Gy` emits a different 475-byte body. For this page and the three Merc updates, VC7.1 `/O2 /Gy` emits the same active instructions but ends each contribution immediately after its last return. The complete compiler contributions measured against retail are:

| HUD method | VC7.0 /O2 and retail | VC7.1 /O2 |
| --- | ---: | ---: |
| EndGame update | 608 | 598 |
| Merc stick shock | 240 | 230 |
| Merc extinguisher | 320 | 318 |
| Merc movement | 144 | 138 |
| Merc and Spy CloseScreen | 16 | 5 |

The two CloseScreen contributions under VC7.0 `/O1` also end immediately after the five-byte jump. The VC7.0 speed-optimized recipe reproduces the eleven trailing NOPs in both contributions and the exact retail destination. The jump itself admits multiple compiler recipes. EndGame's persistent-data event uses registered name 1039341, `CurLevelIsTutorial`. The SBase.u function property chain names its two output arguments `NumTut` and `NumTeam`.
