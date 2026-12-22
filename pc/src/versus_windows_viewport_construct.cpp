// versus_windows_viewport_construct.cpp -- UWindowsViewport's constructor
//
// The first viewport also sets up DirectInput's mouse and joystick. The texts of the failed calls
// are built and dropped: the function that took them does nothing in this build.
#include "versus_windows_viewport.h"

inline void *operator new(unsigned int Size, const TCHAR *Tag) { return GMalloc->Malloc(Size, Tag); }

extern "C" {
__declspec(dllimport) HWND __stdcall GetDesktopWindow();
__declspec(dllimport) HDC __stdcall GetDC(HWND Window);
__declspec(dllimport) INT __stdcall ReleaseDC(HWND Window, HDC Context);
__declspec(dllimport) INT __stdcall GetDeviceCaps(HDC Context, INT Index);
void *__cdecl memset(void *Dest, int Value, unsigned int Count);
}
#pragma intrinsic(memset)

#define FAILED(Result) ((LONG)(Result) < 0)

enum { BITSPIXEL = 12 };
enum {
    IDC_ARROW = 0x7f00,
    IDC_WAIT = 0x7f02,
    IDC_SIZENWSE = 0x7f82,
    IDC_SIZENESW = 0x7f83,
    IDC_SIZEWE = 0x7f84,
    IDC_SIZENS = 0x7f85,
    IDC_SIZEALL = 0x7f86
};
enum { DI8DEVCLASS_GAMECTRL = 4, DIEDFL_ATTACHEDONLY = 1, DIDFT_AXIS = 3 };

// A property of an input device that is one number, with its header.
struct FInputProperty {
    DWORD Size;
    DWORD HeaderSize;
    DWORD Object;
    DWORD How;
    DWORD Data;
};
struct FInputCapabilities {
    DWORD Size;
    DWORD unk_4[10];
};
#define INPUT_PROPERTY_BUFFERSIZE (*(const FGuid *)1)
#define INPUT_PROPERTY_AXISMODE (*(const FGuid *)2)

extern const FGuid GUID_SysMouse;
extern const FInputDataFormat c_dfDIMouse;
extern const FInputDataFormat c_dfDIJoystick2;

// The window that shows a viewport.
class WWindowsViewportWindow : public WWindow {
public:
    WWindowsViewportWindow(UWindowsViewport *InViewport) : Viewport(InViewport) {}
    virtual ~WWindowsViewportWindow();

    UWindowsViewport *Viewport;
};

// Reports a failed DirectInput call; only the text's construction is left in this build.
inline void DirectInputError(FString Text, LONG Result)
{
}

// UWindowsViewport::UWindowsViewport
UWindowsViewport::UWindowsViewport() : Status(0)
{
    Window = new(L"new") WWindowsViewportWindow(this);

    HWND Desktop = GetDesktopWindow();
    HDC Context = GetDC(Desktop);
    if (GetDeviceCaps(Context, BITSPIXEL) != 32) {
        ColorBytes = 4;
        bFullscreenOnly = 1;
    } else {
        ColorBytes = 4;
        bFullscreenOnly = 0;
    }
    ReleaseDC(Desktop, Context);

    SavedCursor.x = -1;
    Cursors[0] = LoadCursorW(0, (const TCHAR *)IDC_ARROW);
    Cursors[1] = LoadCursorW(0, (const TCHAR *)IDC_SIZEALL);
    Cursors[2] = LoadCursorW(0, (const TCHAR *)IDC_SIZENESW);
    Cursors[3] = LoadCursorW(0, (const TCHAR *)IDC_SIZENS);
    Cursors[4] = LoadCursorW(0, (const TCHAR *)IDC_SIZENWSE);
    Cursors[5] = LoadCursorW(0, (const TCHAR *)IDC_SIZEWE);
    Cursors[6] = LoadCursorW(0, (const TCHAR *)IDC_WAIT);

    LONG Result;
    if (!Mouse) {
        Result = DirectInput->CreateDevice(GUID_SysMouse, &Mouse, 0);
        if (FAILED(Result))
            DirectInputError(L"Couldn't create mouse device", Result);
        Result = Mouse->SetDataFormat(&c_dfDIMouse);
        if (FAILED(Result))
            DirectInputError(L"Couldn't set mouse data format", Result);

        FInputProperty Property;
        Property.Size = sizeof(FInputProperty);
        Property.HeaderSize = 16;
        Property.Object = 0;
        Property.How = 0;
        Property.Data = 1024;
        Result = Mouse->SetProperty(INPUT_PROPERTY_BUFFERSIZE, &Property);
        if (FAILED(Result))
            DirectInputError(L"Couldn't set mouse buffer size", Result);
        Property.Data = 1;
        Result = Mouse->SetProperty(INPUT_PROPERTY_AXISMODE, &Property);
        if (FAILED(Result))
            DirectInputError(L"Couldn't set relative axis mode for mouse", Result);
    }

    memset(JoystickKeys, 0, sizeof(JoystickKeys));
    if (!Joystick) {
        Result = DirectInput->EnumDevices(DI8DEVCLASS_GAMECTRL, EnumJoysticks, 0,
            DIEDFL_ATTACHEDONLY);
        if (FAILED(Result))
            DirectInputError(L"Couldn't enumerate devices", Result);
        if (Joystick) {
            Result = Joystick->SetDataFormat(&c_dfDIJoystick2);
            if (FAILED(Result))
                DirectInputError(L"Couldn't set joystick data format", Result);
            JoystickCapabilities.Size = sizeof(FInputCapabilities);
            Result = Joystick->GetCapabilities(&JoystickCapabilities);
            if (FAILED(Result))
                DirectInputError(L"Couldn't get joystick caps", Result);
            Result = Joystick->EnumObjects(EnumJoystickAxes, 0, DIDFT_AXIS);
            if (FAILED(Result))
                DirectInputError(L"Couldn't enumerate joystick axis", Result);
        }
    }
    Captured = 0;
    PovKey = 0;
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_Escape()
{
    Escape(&GMalloc);
}
void Driver_InternalConstructor(void *Place)
{
    new(Place) UWindowsViewport;
}
UViewport *Driver_NewViewport(UWindowsClient *Client, FName Name)
{
    return new(Client, Name) UWindowsViewport();
}
