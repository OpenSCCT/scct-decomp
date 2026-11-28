# Spy HUD screen update

The fifth virtual slot after the destructor in the Spy HUD vtable at 0x10BE0E00 points to 0x10B2CAF0. The return at 0x10B2CF3D consumes both arguments and ends at the next function, 0x10B2CF40. All 1,104 bytes belong to this routine.

The screen allocates four concrete pages. Their constructors select the spectator, spy binocular, sticky-camera or spy interaction HUD and their allocation sizes are 0xAD0, 0x24C, 0x1F0 and 0xBC. The IsSpectating event uses name 848927. Two calls to the state predicate use names 2036 and 2034, registered as s_Binoculars_Att and s_StickyCam_MenuInteraction. SPlayerController.IManager is the reflected reference to SInteractionManager at +0x794. Its HasUsableInteractions native wrapper calls the same predicate used by this screen. The active page's visibility is returned as a byte in the four inlined getter calls. The two direct tests on the sticky-camera area use its Visible field.

The C++ exception prologue installs the handler at 0x10BC3CCC. Four constructor states cover the four allocations. Each corresponding cleanup funclet releases the allocation from the saved parameter slot if its constructor throws.

| Compiler and switches | Result |
| --- | --- |
| Microsoft C++ 13.00.9466, `/O2 /Gy /GX` | All 1,104 bytes match. |
| Microsoft C++ 13.00.9466, `/Ox /Gy /GX` | All 1,104 bytes match. |
| Microsoft C++ 13.00.9466, `/O2 /Gy` | 960 bytes. The constructor cleanup states and their handler are absent. |
| Microsoft C++ 13.10.3052, `/O2 /Gy /GX` | All 1,104 bytes match. |

The receipt uses the 13.00.9466 compiler identified in the Versus Rich header. Both tested VC7 compilers reproduce the complete primary function with exception handling enabled. The emitted instructions leave the choice of those two compiler builds open.
