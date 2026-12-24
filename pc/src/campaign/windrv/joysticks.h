// joysticks.h -- the joysticks of this machine and how their axes and buttons are assigned
//
// The assignments are kept in two ini files, "Joysticks" of the user and "JoysticksDefault" of the game, with one
// section "Joystick%i" for each model. The class of the manager is named by its registration; all other names
// are invented unless a text of the ini files gives them.
#ifndef CAMPAIGN_WINDRV_JOYSTICKS_H
#define CAMPAIGN_WINDRV_JOYSTICKS_H

#include "../core/containers.h"
#include "../object/class.h"
#include "direct_input.h"

// The axes of a joystick by the names of the ini files.
enum EJoystickAxis {
    JOYAXIS_None,
    JOYAXIS_X,
    JOYAXIS_Y,
    JOYAXIS_Z,
    JOYAXIS_RotationX,
    JOYAXIS_RotationY,
    JOYAXIS_RotationZ,
    JOYAXIS_Slider0,
    JOYAXIS_Slider1
};

enum { JOYSTICK_BUTTONS = 16 };

// One joystick: 0x9c bytes
class FJoystick {
public:
    FJoystick();
    FJoystick(FInputDevice *InDevice);

    // The place of an axis that has a job, or 0 when nothing is assigned to the job.
    UBOOL GetStrafe(FInputJoystickState *State, LONG *Value);           // 0x3c8b60
    UBOOL GetForwardBackward(FInputJoystickState *State, LONG *Value);  // 0x3c8b90
    UBOOL GetTurnHead(FInputJoystickState *State, LONG *Value);         // 0x3c8bc0
    UBOOL GetLookUpDown(FInputJoystickState *State, LONG *Value);       // 0x3c8bf0
    UBOOL GetFire(FInputJoystickState *State, LONG *Value);             // 0x3c8c20
    UBOOL GetAltFire(FInputJoystickState *State, LONG *Value);          // 0x3c8c50
    UBOOL IsDPadPressed(FInputJoystickState *State, INT Key);           // 0x3c88c0
    LONG GetAxis(FInputJoystickState *State, INT Axis);                 // 0x3c8960

    // All commands in one list: those of the buttons, then up, down, left and right of the digital pad.
    void SetBindings(const TArray<FString> &Bindings);                  // 0x3c8c80
    void GetBindings(TArray<FString> &Bindings);                        // 0x3c9420

    void LoadAxes(const TCHAR *Section, const TCHAR *Filename);         // 0x3c8d30
    void LoadBindings(const TCHAR *Section, const TCHAR *Filename);     // 0x3c8f10
    void ReloadBindings(const TCHAR *Section, const TCHAR *Filename);   // 0x3c97e0
    void Save(const TCHAR *Section, const TCHAR *Filename);             // 0x3c9180
    void ReadBindings(TArray<FString> &Bindings, const TCHAR *Section, const TCHAR *Filename);  // 0x3c9a50

    FInputDevice      *Device;              // 0x0
    FInputCapabilities Capabilities;        // 0x4
    _WORD              VendorID;            // 0x30
    _WORD              ProductID;           // 0x32
    FString            ProductName;         // 0x34
    INT                AxisStrafe;          // 0x40, EJoystickAxis
    INT                AxisForwardBackward; // 0x44
    INT                AxisTurnHead;        // 0x48
    INT                AxisLookUpDown;      // 0x4c
    INT                AxisFire;            // 0x50
    INT                AxisAltFire;         // 0x54
    TArray<FString>    Buttons;             // 0x58, the commands of the buttons
    FString            DPadUp;              // 0x64
    FString            DPadDown;            // 0x70
    FString            DPadLeft;            // 0x7c
    FString            DPadRight;           // 0x88
    INT                SectionIndex;        // 0x94, its section in the ini file, or -1
    UBOOL              bAcquired;           // 0x98
};

// WinDrv.WinJoystickMgr: 0x48 bytes
class UWinJoystickMgr : public UObject {
public:
    UWinJoystickMgr();
    virtual ~UWinJoystickMgr() { ConditionalDestroy(); }
    virtual void Destroy();
    virtual void ShutdownAfterError();
    virtual void PostEditChange();

    void StaticConstructor();                                           // 0x3c74d0

    INT GetCurrentJoystick();                                           // 0x3c7270
    void SetCurrentJoystick(INT Index);                                 // 0x3c7650
    UBOOL HasCurrentJoystick();                                         // 0x3c7690
    FJoystick &GetCurrent();                                            // 0x3c76b0
    FJoystick *GetCurrentPointer();                                     // 0x3c76c0
    void SetBindings(INT Index, const TArray<FString> &Bindings);       // 0x3c76d0
    void Acquire();                                                     // 0x3c7700
    void Unacquire();                                                   // 0x3c7740
    UBOOL GetCurrentName(FString &Name);                                // 0x3c7910
    void RestoreDefaults(INT Index);                                    // 0x3c79a0
    UBOOL OpenDevice(FInputDevice *Device, DWORD CooperativeFlags);     // 0x3c7a50
    UBOOL ReadIdentity(FJoystick *Joystick);                            // 0x3c7ae0
    UBOOL LoadJoystick(FJoystick *Joystick);                            // 0x3c7c00
    void SaveJoystick(FJoystick *Joystick, bool bOnlyNew);              // 0x3c7e80
    void SaveCurrent();                                                 // 0x3c7f10
    UBOOL GetNames(TArray<FString> &Names);                             // 0x3c7f80
    UBOOL GetBindings(INT Index, TArray<FString> &Bindings);            // 0x3c8090
    UBOOL GetDefaultBindings(INT Index, TArray<FString> &Bindings);     // 0x3c80e0
    UBOOL ReadCapabilities(FJoystick *Joystick);                        // 0x3c81b0
    void ReleaseDevices();                                              // 0x3c84d0
    void Init(DWORD CooperativeFlags);                                  // 0x3c8610

    // Gives an axis the range of a signed word.
    static BOOL __stdcall SetAxisRange(const FInputObjectInstance *Object, void *Device);       // 0x3c7280
    static BOOL __stdcall AddJoystick(const FInputDeviceInstance *Instance, void *Manager);     // 0x3c83a0

    UBOOL             UseJoystick;              // 0x28
    BYTE              unk_2c[0x4];
    INT               CurrentJoyVendorID;       // 0x30
    INT               CurrentJoyProductID;      // 0x34
    INT               CurrentJoystick;          // 0x38, or -1
    TArray<FJoystick> Joysticks;                // 0x3c

    DECLARE_LAZY_CLASS_IN(UWinJoystickMgr, L"WinDrv")
};

extern TCHAR GJoysticksIni[256];                // 0x111c8568, the ini file of the user
extern FInputInterface *GDirectInput;           // 0x11230514

#endif // CAMPAIGN_WINDRV_JOYSTICKS_H
