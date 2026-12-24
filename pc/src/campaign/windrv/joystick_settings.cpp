// joystick_settings.cpp -- FJoystick, one joystick with its assignments and the ini file that keeps them
#include "joysticks.h"
#include "../core/app_strings.h"
#include "../core/compiled_out_check.h"
#include "../core/config_cache.h"
#include "../core/fstring_inline.h"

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

// DirectInputError (0x3c8870)
void DirectInputError(FString Text, HRESULT Result, UBOOL bFatal)
{
}

// FJoystick::IsDPadPressed (0x3c88c0)
//
// Whether the first digital pad points to one of the four sides (keys 0x97 to 0x9a). A diagonal presses two.
UBOOL FJoystick::IsDPadPressed(FInputJoystickState *State, INT Key)
{
    if (LOWORD(State->Pov[0]) != 0xffff) {
        switch (Key) {
        case 0x97:
            return State->Pov[0] >= 31500 || State->Pov[0] <= 4500;
        case 0x98:
            return State->Pov[0] >= 13500 && State->Pov[0] <= 22500;
        case 0x99:
            return State->Pov[0] >= 22500 && State->Pov[0] <= 31500;
        case 0x9a:
            return State->Pov[0] >= 4500 && State->Pov[0] <= 13500;
        }
    }
    return 0;
}

// FJoystick::GetAxis (0x3c8960)
//
// The place of an axis.
LONG FJoystick::GetAxis(FInputJoystickState *State, INT Axis)
{
    switch (Axis) {
    case JOYAXIS_X:
        return State->X;
    case JOYAXIS_Y:
        return State->Y;
    case JOYAXIS_Z:
        return State->Z;
    case JOYAXIS_RotationX:
        return State->RotationX;
    case JOYAXIS_RotationY:
        return State->RotationY;
    case JOYAXIS_RotationZ:
        return State->RotationZ;
    case JOYAXIS_Slider0:
        return State->Slider[0];
    case JOYAXIS_Slider1:
        return State->Slider[1];
    }
    return 0;
}

// FindAxis (0x3c89f0)
//
// The axis with this name, or JOYAXIS_None.
INT FindAxis(const TCHAR *Name)
{
    if (!Name || !appStrcmp(Name, L""))
        return JOYAXIS_None;
    if (!appStricmp(Name, AxisXName))
        return JOYAXIS_X;
    if (!appStricmp(Name, AxisYName))
        return JOYAXIS_Y;
    if (!appStricmp(Name, AxisZName))
        return JOYAXIS_Z;
    if (!appStricmp(Name, AxisRotationXName))
        return JOYAXIS_RotationX;
    if (!appStricmp(Name, AxisRotationYName))
        return JOYAXIS_RotationY;
    if (!appStricmp(Name, AxisRotationZName))
        return JOYAXIS_RotationZ;
    if (!appStricmp(Name, Slider0Name))
        return JOYAXIS_Slider0;
    if (!appStricmp(Name, Slider1Name))
        return JOYAXIS_Slider1;
    return JOYAXIS_None;
}

// GetAxisName (0x3c8af0)
//
// The name of an axis, or 0.
const TCHAR *GetAxisName(INT Axis)
{
    switch (Axis) {
    case JOYAXIS_X:
        return AxisXName;
    case JOYAXIS_Y:
        return AxisYName;
    case JOYAXIS_Z:
        return AxisZName;
    case JOYAXIS_RotationX:
        return AxisRotationXName;
    case JOYAXIS_RotationY:
        return AxisRotationYName;
    case JOYAXIS_RotationZ:
        return AxisRotationZName;
    case JOYAXIS_Slider0:
        return Slider0Name;
    case JOYAXIS_Slider1:
        return Slider1Name;
    }
    return 0;
}

// FJoystick::GetStrafe (0x3c8b60)
UBOOL FJoystick::GetStrafe(FInputJoystickState *State, LONG *Value)
{
    if (AxisStrafe) {
        *Value = GetAxis(State, AxisStrafe);
        return 1;
    }
    return 0;
}

// FJoystick::GetForwardBackward (0x3c8b90)
UBOOL FJoystick::GetForwardBackward(FInputJoystickState *State, LONG *Value)
{
    if (AxisForwardBackward) {
        *Value = GetAxis(State, AxisForwardBackward);
        return 1;
    }
    return 0;
}

// FJoystick::GetTurnHead (0x3c8bc0)
UBOOL FJoystick::GetTurnHead(FInputJoystickState *State, LONG *Value)
{
    if (AxisTurnHead) {
        *Value = GetAxis(State, AxisTurnHead);
        return 1;
    }
    return 0;
}

// FJoystick::GetLookUpDown (0x3c8bf0)
UBOOL FJoystick::GetLookUpDown(FInputJoystickState *State, LONG *Value)
{
    if (AxisLookUpDown) {
        *Value = GetAxis(State, AxisLookUpDown);
        return 1;
    }
    return 0;
}

// FJoystick::GetFire (0x3c8c20)
UBOOL FJoystick::GetFire(FInputJoystickState *State, LONG *Value)
{
    if (AxisFire) {
        *Value = GetAxis(State, AxisFire);
        return 1;
    }
    return 0;
}

// FJoystick::GetAltFire (0x3c8c50)
UBOOL FJoystick::GetAltFire(FInputJoystickState *State, LONG *Value)
{
    if (AxisAltFire) {
        *Value = GetAxis(State, AxisAltFire);
        return 1;
    }
    return 0;
}

// FJoystick::SetBindings (0x3c8c80)
void FJoystick::SetBindings(const TArray<FString> &Bindings)
{
    check(Bindings.Num() > 0);
    INT i;
    for (i = 0; i < Bindings.Num() && i < JOYSTICK_BUTTONS; i++)
        Buttons(i) = Bindings(i);
    if (i < Bindings.Num())
        DPadUp = Bindings(i++);
    if (i < Bindings.Num())
        DPadDown = Bindings(i++);
    if (i < Bindings.Num())
        DPadLeft = Bindings(i++);
    if (i < Bindings.Num())
        DPadRight = Bindings(i++);
}

// FJoystick::LoadAxes (0x3c8d30)
//
// Takes over the axes that the section names.
void FJoystick::LoadAxes(const TCHAR *Section, const TCHAR *Filename)
{
    FString Name;
    if (GConfig->GetString(Section, AxisStrafeKey, Name, Filename)) {
        INT Axis = FindAxis(*Name);
        if (Axis)
            AxisStrafe = Axis;
    }
    if (GConfig->GetString(Section, AxisForwardBackwardKey, Name, Filename)) {
        INT Axis = FindAxis(*Name);
        if (Axis)
            AxisForwardBackward = Axis;
    }
    if (GConfig->GetString(Section, AxisTurnHeadKey, Name, Filename)) {
        INT Axis = FindAxis(*Name);
        if (Axis)
            AxisTurnHead = Axis;
    }
    if (GConfig->GetString(Section, AxisLookUpDownKey, Name, Filename)) {
        INT Axis = FindAxis(*Name);
        if (Axis)
            AxisLookUpDown = Axis;
    }
    if (GConfig->GetString(Section, AxisFireKey, Name, Filename)) {
        INT Axis = FindAxis(*Name);
        if (Axis)
            AxisFire = Axis;
    }
    if (GConfig->GetString(Section, AxisAltFireKey, Name, Filename)) {
        INT Axis = FindAxis(*Name);
        if (Axis)
            AxisAltFire = Axis;
    }
}

// FJoystick::LoadBindings (0x3c8f10)
//
// Appends the commands of the section to Buttons and takes over those of the digital pad.
void FJoystick::LoadBindings(const TCHAR *Section, const TCHAR *Filename)
{
    check(Section);
    FString Command;
    for (INT i = 0; i < JOYSTICK_BUTTONS; i++) {
        FString Key = FString::Printf(ButtonKey, i + 1);
        if (GConfig->GetString(Section, *Key, Command, Filename))
            new (Buttons) FString(Command);
        else
            new (Buttons) FString(L"");
    }
    if (GConfig->GetString(Section, DPadUpKey, Command, Filename))
        DPadUp = Command;
    if (GConfig->GetString(Section, DPadDownKey, Command, Filename))
        DPadDown = Command;
    if (GConfig->GetString(Section, DPadLeftKey, Command, Filename))
        DPadLeft = Command;
    if (GConfig->GetString(Section, DPadRightKey, Command, Filename))
        DPadRight = Command;
}

// FJoystick::Save (0x3c9180)
//
// Writes everything to the section.
void FJoystick::Save(const TCHAR *Section, const TCHAR *Filename)
{
    GConfig->SetString(Section, ProductNameKey, *ProductName, Filename);
    GConfig->SetInt(Section, VendorIDKey, VendorID, Filename);
    GConfig->SetInt(Section, ProductIDKey, ProductID, Filename);
    GConfig->SetString(Section, AxisStrafeKey, GetAxisName(AxisStrafe), Filename);
    GConfig->SetString(Section, AxisForwardBackwardKey, GetAxisName(AxisForwardBackward), Filename);
    GConfig->SetString(Section, AxisTurnHeadKey, GetAxisName(AxisTurnHead), Filename);
    GConfig->SetString(Section, AxisLookUpDownKey, GetAxisName(AxisLookUpDown), Filename);
    if (AxisFire)
        GConfig->SetString(Section, AxisFireKey, GetAxisName(AxisFire), Filename);
    if (AxisAltFire)
        GConfig->SetString(Section, AxisAltFireKey, GetAxisName(AxisAltFire), Filename);
    for (INT i = 0; i < JOYSTICK_BUTTONS; i++) {
        FString Key = FString::Printf(ButtonKey, i + 1);
        GConfig->SetString(Section, *Key, *Buttons(i), Filename);
    }
    GConfig->SetString(Section, DPadUpKey, *DPadUp, Filename);
    GConfig->SetString(Section, DPadDownKey, *DPadDown, Filename);
    GConfig->SetString(Section, DPadLeftKey, *DPadLeft, Filename);
    GConfig->SetString(Section, DPadRightKey, *DPadRight, Filename);
}

// FJoystick::GetBindings (0x3c9420)
void FJoystick::GetBindings(TArray<FString> &Bindings)
{
    for (INT i = 0; i < Buttons.Num(); i++)
        new (Bindings) FString(Buttons(i));
    while (Bindings.Num() < JOYSTICK_BUTTONS)
        new (Bindings) FString(L"");
    new (Bindings) FString(DPadUp);
    new (Bindings) FString(DPadDown);
    new (Bindings) FString(DPadLeft);
    new (Bindings) FString(DPadRight);
}

// FJoystick::ReloadBindings (0x3c97e0)
//
// The commands of the section in place of all others.
void FJoystick::ReloadBindings(const TCHAR *Section, const TCHAR *Filename)
{
    check(Section);
    Buttons.Empty();
    FString Command;
    for (INT i = 0; i < JOYSTICK_BUTTONS; i++) {
        FString Key = FString::Printf(ButtonKey, i + 1);
        if (GConfig->GetString(Section, *Key, Command, Filename))
            new (Buttons) FString(Command);
        else
            new (Buttons) FString(L"");
    }
    if (GConfig->GetString(Section, DPadUpKey, Command, Filename))
        DPadUp = Command;
    if (GConfig->GetString(Section, DPadDownKey, Command, Filename))
        DPadDown = Command;
    if (GConfig->GetString(Section, DPadLeftKey, Command, Filename))
        DPadLeft = Command;
    if (GConfig->GetString(Section, DPadRightKey, Command, Filename))
        DPadRight = Command;
}

// FJoystick::ReadBindings (0x3c9a50)
//
// The commands of the section without giving them to the joystick.
void FJoystick::ReadBindings(TArray<FString> &Bindings, const TCHAR *Section, const TCHAR *Filename)
{
    Bindings.Empty();
    check(Section);
    FString Command;
    for (INT i = 0; i < JOYSTICK_BUTTONS; i++) {
        FString Key = FString::Printf(ButtonKey, i + 1);
        if (GConfig->GetString(Section, *Key, Command, Filename))
            new (Bindings) FString(Command);
        else
            new (Bindings) FString(L"");
    }
    if (GConfig->GetString(Section, DPadUpKey, Command, Filename))
        new (Bindings) FString(Command);
    else
        new (Bindings) FString(L"");
    if (GConfig->GetString(Section, DPadDownKey, Command, Filename))
        new (Bindings) FString(Command);
    else
        new (Bindings) FString(L"");
    if (GConfig->GetString(Section, DPadLeftKey, Command, Filename))
        new (Bindings) FString(Command);
    else
        new (Bindings) FString(L"");
    if (GConfig->GetString(Section, DPadRightKey, Command, Filename))
        new (Bindings) FString(Command);
    else
        new (Bindings) FString(L"");
}

// FJoystick::FJoystick (0x3c9f20)
//
// The assignments of a joystick that no section describes.
FJoystick::FJoystick()
    : Device(0), VendorID(0), ProductID(0), AxisStrafe(JOYAXIS_X), AxisForwardBackward(JOYAXIS_Y),
      AxisTurnHead(JOYAXIS_RotationZ), AxisLookUpDown(JOYAXIS_Slider0), AxisFire(JOYAXIS_None),
      AxisAltFire(JOYAXIS_None), SectionIndex(-1), bAcquired(0)
{
}

// FJoystick::FJoystick (0x3c9fb0)
FJoystick::FJoystick(FInputDevice *InDevice)
    : Device(InDevice), VendorID(0), ProductID(0), AxisStrafe(JOYAXIS_X), AxisForwardBackward(JOYAXIS_Y),
      AxisTurnHead(JOYAXIS_RotationX), AxisLookUpDown(JOYAXIS_RotationY), AxisFire(JOYAXIS_None),
      AxisAltFire(JOYAXIS_None), SectionIndex(-1), bAcquired(0)
{
}
