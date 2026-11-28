# Spy HUD energy gauge

The P_HudATT vtable at 0x10be0e00 has 0x10b2cf40 in slot 33. The Spy resource initializer resolves A_JaugeEnergie, jaugeinterne and the two jaugeindicator children. The SBase.SPawnAttaque package properties identify the integer EnergyLevelMax at 0xb8c and the float EnergyLevel at 0xb94. Below full energy, this updater scales the inner gauge to the pawn's energy fraction and places both side indicators half an indicator height above the bar's top. It hides the entire area at full energy.

VC7.0 13.00.9466 with /O2 /Gy /GX generates a 640-byte COFF section. Its 625 instruction bytes reproduce the retail function through the RET at 0x10b2d1b0, followed by fifteen NOPs before the next virtual target. VC7.1 13.10.3052 with the same switches emits 631 instruction bytes and assigns different registers and stack slots. The VC7.0 /O1 /Gy /GX body uses the out-of-line exception prologue and runs to 546 bytes. Omitting /GX from the VC7.0 speed build yields 576 bytes and eliminates the retail exception-registration frame.

The retail body constructs and destroys a 32-byte MgmInterpolator on its stack. Its frame handler at 0x10bc3ce8 is pushed before the pawn test and the interpolator's lifetime state is active while the three region positions are changed. The receipt includes this exception path and all address operands in the 625-byte body.
