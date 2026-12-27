// windrv_globals.h -- the globals that the sources of this folder share
#ifndef CAMPAIGN_WINDRV_WINDRV_GLOBALS_H
#define CAMPAIGN_WINDRV_WINDRV_GLOBALS_H

#include "../core/containers.h"

extern UBOOL GIsSlowTask;               // 0x112327b8, name taken over from Versus

// The ini file of the joysticks, and the keys of the section that the manager writes for each of them.
extern const TCHAR *GJoysticksDefaultIni;       // 0x111c8768, L"JoysticksDefault"
extern const TCHAR *JoystickSectionFormat;      // 0x111c876c, L"Joystick%i"
extern const TCHAR *ManagerProductNameKey;      // 0x111c8770, L"ProductName"
extern const TCHAR *ManagerVendorIDKey;         // 0x111c8774, L"VendorID"
extern const TCHAR *ManagerProductIDKey;        // 0x111c8778, L"ProductID"

// The keys of a joystick's section, and the names of the axes in it.
extern const TCHAR *ProductNameKey;             // 0x111c8834, L"ProductName"
extern const TCHAR *VendorIDKey;                // 0x111c8838, L"VendorID"
extern const TCHAR *ProductIDKey;               // 0x111c883c, L"ProductID"
extern const TCHAR *AxisStrafeKey;              // 0x111c8840, L"AxisStrafe"
extern const TCHAR *AxisForwardBackwardKey;     // 0x111c8844, L"AxisForwardBackward"
extern const TCHAR *AxisTurnHeadKey;            // 0x111c8848, L"AxisTurnHead"
extern const TCHAR *AxisLookUpDownKey;          // 0x111c884c, L"AxisLookUpDown"
extern const TCHAR *AxisFireKey;                // 0x111c8850, L"AxisFireToJoy15"
extern const TCHAR *AxisAltFireKey;             // 0x111c8854, L"AxisAltFireToJoy16"
extern const TCHAR *AxisXName;                  // 0x111c8858, L"Axis_X"
extern const TCHAR *AxisYName;                  // 0x111c885c, L"Axis_Y"
extern const TCHAR *AxisZName;                  // 0x111c8860, L"Axis_Z"
extern const TCHAR *AxisRotationXName;          // 0x111c8864, L"Axis_Rotation_X"
extern const TCHAR *AxisRotationYName;          // 0x111c8868, L"Axis_Rotation_Y"
extern const TCHAR *AxisRotationZName;          // 0x111c886c, L"Axis_Rotation_Z"
extern const TCHAR *Slider0Name;                // 0x111c8870, L"Slider_0"
extern const TCHAR *Slider1Name;                // 0x111c8874, L"Slider_1"
extern const TCHAR *ButtonKey;                  // 0x111c8878, L"Joy%i"
extern const TCHAR *DPadUpKey;                  // 0x111c887c, L"DPadUp"
extern const TCHAR *DPadDownKey;                // 0x111c8880, L"DPadDown"
extern const TCHAR *DPadLeftKey;                // 0x111c8884, L"DPadLeft"
extern const TCHAR *DPadRightKey;               // 0x111c8888, L"DPadRight"

#endif // CAMPAIGN_WINDRV_WINDRV_GLOBALS_H
