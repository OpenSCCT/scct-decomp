// versus_windows_joystick_callbacks.cpp -- what DirectInput calls while the viewport looks for a joystick
#include "versus_windows_viewport.h"

#define FAILED(Result) ((LONG)(Result) < 0)
enum { ENUMERATION_STOP = 0, ENUMERATION_CONTINUE = 1 };
enum { OBJECT_BY_OFFSET = 1 };
#define INPUT_PROPERTY_RANGE (*(const FGuid *)4)

// The parts read here of what DirectInput says about a device and about one of its axes.
struct FInputDeviceInstance {
    DWORD Size;
    BYTE InstanceId[16];
};
struct FInputObjectInstance {
    DWORD Size;
    BYTE TypeId[16];
    DWORD Offset;
};

// A property of an input device that is a range, with its header.
struct FInputProperty {
    DWORD Size;
    DWORD HeaderSize;
    DWORD Object;
    DWORD How;
    LONG Lowest;
    LONG Highest;
};

// UWindowsViewport::EnumJoysticks: keeps the first joystick that can be opened.
BOOL __stdcall UWindowsViewport::EnumJoysticks(const void *Device, void *Context)
{
    const FInputDeviceInstance *Instance = (const FInputDeviceInstance *)Device;
    if (FAILED(DirectInput->CreateDevice(*(const FGuid *)Instance->InstanceId, &Joystick, 0))) {
        Joystick = 0;
        return ENUMERATION_CONTINUE;
    }
    return ENUMERATION_STOP;
}

// UWindowsViewport::EnumJoystickAxes: gives an axis the range 0 to 65535.
BOOL __stdcall UWindowsViewport::EnumJoystickAxes(const void *Object, void *Context)
{
    FInputProperty Range;
    Range.Size = sizeof(FInputProperty);
    Range.HeaderSize = 16;
    Range.Object = ((const FInputObjectInstance *)Object)->Offset;
    Range.How = OBJECT_BY_OFFSET;
    Range.Lowest = 0;
    Range.Highest = 0xffff;
    Joystick->SetProperty(INPUT_PROPERTY_RANGE, &Range);
    return ENUMERATION_CONTINUE;
}
