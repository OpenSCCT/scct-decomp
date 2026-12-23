// windows_viewport.cpp -- UWindowsViewport, the Windows driver's viewport
#include "viewport.h"
#include "../input/input_globals.h"
#include "../lib/directx/dinput8_formats.h"
#include "viewport_window.h"
#include "../lib/crt/kept_text.h"

#define BLIT_Fullscreen 0x0001
#define BLIT_Temporary 0x0002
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

enum { DI8DEVCLASS_GAMECTRL = 4, DIEDFL_ATTACHEDONLY = 1 };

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

// Reports a failed DirectInput call; only the text's construction is left in this build.
inline void DirectInputError(FString Text, LONG Result)
{
}

INT __cdecl appSprintf(TCHAR *Dest, const TCHAR *Format, ...);

// The console whose version of the game the program shows, after the member at 0x68.
struct FPlatformInfo {
    BYTE unk_0[0x68];
    INT ShownPlatform;
};

extern FPlatformInfo *GPlatformInfo;
enum { SHOWN_PSX2 = 1, SHOWN_XBOX = 2, SHOWN_PC = 3 };
enum { WM_CHAR = 0x0102, WM_COMMAND = 0x0111 };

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
        Result = Mouse->SetDataFormat(&c_dfDIMouse2);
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

// UWindowsViewport::Destroy: frees the input devices, the temporary picture and the window.
void UWindowsViewport::Destroy()
{
    UViewport::Destroy();
    if (Mouse) {
        Mouse->Release();
        Mouse = 0;
    }
    if (Joystick) {
        Joystick->Release();
        Joystick = 0;
    }
    if (BlitFlags & BLIT_Temporary)
        GMalloc->Free(ScreenPointer);
    Window->MaybeDestroy();
    delete Window;
    Window = 0;
}

// UWindowsViewport::ShutdownAfterError: closes the window at once.
void UWindowsViewport::ShutdownAfterError()
{
    if (Window->hWnd)
        DestroyWindow(Window->hWnd);
}

// UWindowsViewport::Repaint: has the engine draw this viewport.
void UWindowsViewport::Repaint(UBOOL bBlit)
{
    GetOuterUClient()->Engine->Draw(this, bBlit, 0, 0);
}

// UWindowsViewport::IsFullscreen
UBOOL UWindowsViewport::IsFullscreen()
{
    return BlitFlags & BLIT_Fullscreen;
}

// Each use of these texts has its own writable copy.

// UWindowsViewport::UpdateWindowFrame: puts the game's name and version in the title.
void UWindowsViewport::UpdateWindowFrame()
{
    if (HoldCount || !Window->hWnd || (BlitFlags & 3) || !Actor)
        return;
    TCHAR WindowName[200];
    TCHAR Version[80];
    appSprintf(WindowName, GameTitle);
    appSprintf(Version, EmptyVersion);
    switch (GPlatformInfo->ShownPlatform) {
    case SHOWN_PC:
        wcscat(WindowName, *FString::Printf(PCFormat, PCVersion));
        break;
    case SHOWN_XBOX:
        wcscat(WindowName, *FString::Printf(XBOXFormat, XBOXVersion));
        break;
    case SHOWN_PSX2:
        wcscat(WindowName, *FString::Printf(PSX2Format, PSX2Version));
        break;
    }
    Window->SetText(WindowName);
    if (ParentWindow) {
        SendMessageX(ParentWindow, WM_CHAR, 0, 0);
        PostMessageW(ParentWindow, WM_COMMAND, 0x8004, 0);
    }
}

// UWindowsViewport::GetWindow
HWND UWindowsViewport::GetWindow()
{
    return Window->hWnd;
}

// UWindowsViewport::ReadInput: polls the devices of the foreground window's viewport, then
// passes the held keys to the script.
void UWindowsViewport::ReadInput(FLOAT DeltaSeconds)
{
    if (Window->hWnd == GetForegroundWindow()) {
        if (DeltaSeconds != -1.0f)
            UpdateInput(0, DeltaSeconds);
        Input->ReadInput(DeltaSeconds, *GLog);
    }
}

// UWindowsViewport::Lock: refuses to draw while the window is gone, held or has no size.
UBOOL UWindowsViewport::Lock(BYTE *HitData, INT *HitSize)
{
    if ((Window->hWnd && !IsWindow(Window->hWnd)) || HoldCount || !SizeX || !SizeY || !RenDev)
        return 0;
    ScreenStride = SizeX;
    return UViewport::Lock(HitData, HitSize);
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
