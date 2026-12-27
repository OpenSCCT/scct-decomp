// direct_input.h -- the part of DirectInput 8 that the Windows driver uses
//
// The slots, sizes and numbers are those of the calls in this folder. The names of the structures and of
// their members are invented.
#ifndef CAMPAIGN_WINDRV_DIRECT_INPUT_H
#define CAMPAIGN_WINDRV_DIRECT_INPUT_H

#include "../core/windows_com.h"
#include "../window/window_api.h"

#define INPUT_VERSION 0x0800
#define INPUT_LOST ((HRESULT)0x8007001eL)       // another program has the device
#define INPUT_UNPLUGGED ((HRESULT)0x80040209L)  // what a joystick answers that is no longer there; a guess
#define INPUT_CLASS_GAME_CONTROLLER 4
#define INPUT_ATTACHED_ONLY 1
#define INPUT_AXES 3                            // the objects that EnumObjects lists
#define INPUT_EXCLUSIVE 1
#define INPUT_NONEXCLUSIVE 2
#define INPUT_FOREGROUND 4
#define INPUT_NO_WINDOWS_KEY 0x10

// Properties of a device are named by small numbers in the place of an identifier.
#define INPUT_PROPERTY(Number) (*(const GUID *)(Number))
#define INPUT_PROPERTY_BUFFERSIZE INPUT_PROPERTY(1)
#define INPUT_PROPERTY_AXISMODE INPUT_PROPERTY(2)
#define INPUT_PROPERTY_RANGE INPUT_PROPERTY(4)
#define INPUT_PROPERTY_PRODUCTNAME INPUT_PROPERTY(13)
#define INPUT_PROPERTY_VENDOR_AND_PRODUCT INPUT_PROPERTY(24)

struct FInputPropertyHeader {
    DWORD Size;
    DWORD HeaderSize;
    DWORD Object;
    DWORD How;                  // 0: the whole device, 2: Object is the number of one of its objects
};

struct FInputPropertyNumber {
    FInputPropertyHeader Header;
    DWORD Data;
};

struct FInputPropertyRange {
    FInputPropertyHeader Header;
    LONG Min;
    LONG Max;
};

struct FInputPropertyText {
    FInputPropertyHeader Header;
    TCHAR Text[260];
};

struct FInputCapabilities {
    DWORD Size;
    DWORD unk_4;
    DWORD unk_8;
    DWORD unk_c;
    DWORD unk_10;
    DWORD unk_14;
    DWORD unk_18;
    DWORD unk_1c;
    DWORD unk_20;
    DWORD unk_24;
    DWORD unk_28;
};

// One change of a buffered device.
struct FInputEvent {
    DWORD Offset;               // of the button or axis in the state of the device
    DWORD Data;
    DWORD unk_8;
    DWORD unk_c;
    DWORD unk_10;
};

// The state of a joystick.
struct FInputJoystickState {
    LONG X, Y, Z;
    LONG RotationX, RotationY, RotationZ;
    LONG Slider[2];
    DWORD Pov[4];               // the directions of the digital pads, in hundredths of a degree
    BYTE Buttons[128];
    BYTE unk_b0[0x60];
};

struct FInputObjectInstance {
    BYTE unk_0[0x18];
    DWORD Type;
};

struct FInputDeviceInstance {
    DWORD Size;
    GUID Instance;
};

struct FInputDataFormat;

typedef BOOL (__stdcall *FInputObjectCallback)(const FInputObjectInstance *Object, void *Context);
typedef BOOL (__stdcall *FInputDeviceCallback)(const FInputDeviceInstance *Device, void *Context);

struct FInputDevice : public IUnknown {
    virtual HRESULT __stdcall GetCapabilities(FInputCapabilities *Capabilities) = 0;
    virtual HRESULT __stdcall EnumObjects(FInputObjectCallback Callback, void *Context, DWORD Kinds) = 0;
    virtual HRESULT __stdcall GetProperty(const GUID &Property, FInputPropertyHeader *Value) = 0;
    virtual HRESULT __stdcall SetProperty(const GUID &Property, const FInputPropertyHeader *Value) = 0;
    virtual HRESULT __stdcall Acquire() = 0;
    virtual HRESULT __stdcall Unacquire() = 0;
    virtual HRESULT __stdcall GetDeviceState(DWORD Size, void *State) = 0;
    virtual HRESULT __stdcall GetDeviceData(DWORD Size, FInputEvent *Events, DWORD *Count, DWORD Flags) = 0;
    virtual HRESULT __stdcall SetDataFormat(const FInputDataFormat *Format) = 0;
    virtual HRESULT __stdcall VirtualSlot12() = 0;
    virtual HRESULT __stdcall SetCooperativeLevel(HWND Window, DWORD Flags) = 0;
    virtual HRESULT __stdcall VirtualSlot14() = 0;
    virtual HRESULT __stdcall VirtualSlot15() = 0;
    virtual HRESULT __stdcall VirtualSlot16() = 0;
    virtual HRESULT __stdcall VirtualSlot17() = 0;
    virtual HRESULT __stdcall VirtualSlot18() = 0;
    virtual HRESULT __stdcall VirtualSlot19() = 0;
    virtual HRESULT __stdcall VirtualSlot20() = 0;
    virtual HRESULT __stdcall VirtualSlot21() = 0;
    virtual HRESULT __stdcall VirtualSlot22() = 0;
    virtual HRESULT __stdcall VirtualSlot23() = 0;
    virtual HRESULT __stdcall VirtualSlot24() = 0;
    virtual HRESULT __stdcall Poll() = 0;
};

struct FInputInterface : public IUnknown {
    virtual HRESULT __stdcall CreateDevice(const GUID &Id, FInputDevice **Device, IUnknown *Outer) = 0;
    virtual HRESULT __stdcall EnumDevices(DWORD Class, FInputDeviceCallback Callback, void *Context, DWORD Flags) = 0;
};

extern "C" {
HRESULT __stdcall DirectInput8Create(HINSTANCE Instance, DWORD Version, const GUID &Id, FInputInterface **Result,
                                     IUnknown *Outer);
extern const GUID IID_IDirectInput8W;           // 0x1115c660
extern const GUID GUID_SysMouse;                // 0x1115c510
extern const GUID GUID_SysKeyboard;             // 0x1115c500
extern const FInputDataFormat c_dfDIMouse2;     // 0x1116fa5c
extern const FInputDataFormat c_dfDIKeyboard;   // 0x1116f854
extern const FInputDataFormat c_dfDIJoystick2;  // 0x1116fc64
}

// Reports a failed call of DirectInput. In this build only the text is left. The name comes from Versus.
void DirectInputError(FString Text, HRESULT Result, UBOOL bFatal);      // 0x3c8870

#endif // CAMPAIGN_WINDRV_DIRECT_INPUT_H
