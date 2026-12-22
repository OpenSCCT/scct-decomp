// versus_windows_viewport.h -- the Windows driver's client, viewport and window classes
//
// Layouts recovered from the functions at file offsets 0x20f480 to 0x212b00. Class names come
// from the class registrations, and many member names from the script classes.
//
// No evidence is recorded for the other names. CauseInputEvent, TryRenderDevice, SetTopness,
// ViewportWndProc, UpdateWindowFrame, SetModeCursor, EdGetCursor, PerformCreateWindowEx, HoldCount
// and SavedCaps say more than the code shows. The executable has none of them, and the script
// packages only have CauseInputEvent, on the GUI controller. Where they came from is an open
// question: do not cite them as evidence. WindowName and NextControlId are invented.
#ifndef VERSUS_WINDOWS_VIEWPORT_H
#define VERSUS_WINDOWS_VIEWPORT_H

#include "versus_build.h"
#include "unreal_types.h"
#include "unreal_name.h"
#include "windows_dispatch_types.h"
#include "versus_stats_arrays.h"

struct FGuid;
class UClass;
class UObject;
class AActor;
class UViewport;
class UWindowsViewport;

struct tagRECT {
    LONG left, top, right, bottom;
};
typedef tagRECT RECT;
struct tagPOINT {
    LONG x, y;
};
typedef tagPOINT POINT;

extern "C" {
__declspec(dllimport) HWND __stdcall GetForegroundWindow();
__declspec(dllimport) HWND __stdcall GetActiveWindow();
__declspec(dllimport) HWND __stdcall GetFocus();
__declspec(dllimport) HWND __stdcall SetFocus(HWND Window);
__declspec(dllimport) HWND __stdcall SetCapture(HWND Window);
__declspec(dllimport) BOOL __stdcall ReleaseCapture();
__declspec(dllimport) INT __stdcall ShowCursor(BOOL Show);
__declspec(dllimport) BOOL __stdcall ClipCursor(const RECT *Rect);
__declspec(dllimport) BOOL __stdcall GetCursorPos(POINT *Point);
__declspec(dllimport) BOOL __stdcall SetCursorPos(INT X, INT Y);
__declspec(dllimport) HCURSOR __stdcall SetCursor(HCURSOR Cursor);
__declspec(dllimport) BOOL __stdcall GetClientRect(HWND Window, RECT *Rect);
__declspec(dllimport) BOOL __stdcall GetWindowRect(HWND Window, RECT *Rect);
__declspec(dllimport) INT __stdcall MapWindowPoints(HWND From, HWND To, POINT *Points, UINT Count);
__declspec(dllimport) DWORD __stdcall GetWindowThreadProcessId(HWND Window, DWORD *ProcessId);
__declspec(dllimport) DWORD __stdcall GetCurrentThreadId();
__declspec(dllimport) BOOL __stdcall AttachThreadInput(DWORD Attach, DWORD AttachTo, BOOL bAttach);
__declspec(dllimport) BOOL __stdcall SetForegroundWindow(HWND Window);
__declspec(dllimport) BOOL __stdcall IsWindow(HWND Window);
__declspec(dllimport) BOOL __stdcall ShowWindow(HWND Window, INT Command);
__declspec(dllimport) BOOL __stdcall DestroyWindow(HWND Window);
__declspec(dllimport) BOOL __stdcall SetWindowPos(HWND Window, HWND After, INT X, INT Y, INT Width,
    INT Height, UINT Flags);
__declspec(dllimport) HMENU __stdcall GetMenu(HWND Window);
__declspec(dllimport) DWORD __stdcall GetMenuState(HMENU Menu, UINT Id, UINT Flags);
__declspec(dllimport) ATOM __stdcall GlobalDeleteAtom(ATOM Atom);
__declspec(dllimport) INT __cdecl wcscmp(const TCHAR *A, const TCHAR *B);
__declspec(dllimport) TCHAR *__cdecl wcscat(TCHAR *Dest, const TCHAR *Source);
__declspec(dllimport) TCHAR *__cdecl wcsncpy(TCHAR *Dest, const TCHAR *Source, unsigned int Count);
__declspec(dllimport) unsigned int __cdecl wcslen(const TCHAR *Text);
__declspec(dllimport) INT __cdecl _wcsicmp(const TCHAR *A, const TCHAR *B);
}
__declspec(dllimport) LONG __stdcall SendMessageX(HWND Window, UINT Message, UINT wParam,
    LONG lParam);

// Wide entry points; the image reaches them through the Microsoft Layer for Unicode.
extern "C" {
__declspec(dllimport) BOOL __stdcall SystemParametersInfoW(UINT Action, UINT Param, void *Data,
    UINT Flags);
__declspec(dllimport) BOOL __stdcall EnableWindow(HWND Window, BOOL bEnable);
__declspec(dllimport) HCURSOR __stdcall LoadCursorW(HINSTANCE Instance, const TCHAR *Name);
__declspec(dllimport) ATOM __stdcall GlobalAddAtomW(const TCHAR *Name);
__declspec(dllimport) UINT __stdcall MapVirtualKeyW(UINT Code, UINT MapType);
__declspec(dllimport) INT __stdcall GetKeyNameTextW(LONG lParam, TCHAR *Name, INT Count);
__declspec(dllimport) LONG __stdcall GetWindowLongW(HWND Window, INT Index);
__declspec(dllimport) LONG __stdcall SetWindowLongW(HWND Window, INT Index, LONG Value);
__declspec(dllimport) BOOL __stdcall PostMessageW(HWND Window, UINT Message, UINT wParam,
    LONG lParam);
}

struct FPoint {
    INT X, Y;
    FPoint() {}
    FPoint(INT InX, INT InY) : X(InX), Y(InY) {}
    FPoint &operator+=(const FPoint &Other)
    {
        X += Other.X;
        Y += Other.Y;
        return *this;
    }
    FPoint operator+(const FPoint &Other) const { return FPoint(*this) += Other; }
};
struct FRect {
    FPoint Min, Max;
    FRect() {}
    FRect(INT X0, INT Y0, INT X1, INT Y1) : Min(X0, Y0), Max(X1, Y1) {}
    FRect(FPoint InMin, FPoint InMax) : Min(InMin), Max(InMax) {}
    operator RECT *() const { return (RECT *)this; }
    FPoint Size() const { return FPoint(Max.X - Min.X, Max.Y - Min.Y); }
};

struct FVector {
    FLOAT X, Y, Z;
    FVector() {}
    FVector(FLOAT InX, FLOAT InY, FLOAT InZ) : X(InX), Y(InY), Z(InZ) {}
};

class FOutputDevice {
public:
    virtual void Serialize(const TCHAR *Text, EName Event);
};
extern FOutputDevice *GLog;
extern FOutputDevice *GError;
extern TCHAR GCmdLine[];
extern HINSTANCE hInstanceWindow;
extern UBOOL GIsRunning;

class FExec {
public:
    virtual UBOOL Exec(const TCHAR *Cmd, FOutputDevice &Ar);
};

// The COM-style head of UObject, then the object itself: 22 virtual functions.
class FUnknown {
public:
    virtual DWORD __stdcall QueryInterface(const FGuid &RefIID, void **InterfacePtr);
    virtual DWORD __stdcall AddRef();
    virtual DWORD __stdcall Release();
};

class UObject : public FUnknown {
public:
    virtual ~UObject();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5();
    virtual void VirtualSlot6();
    virtual void VirtualSlot7();
    virtual void VirtualSlot8();
    virtual void Destroy();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void ShutdownAfterError();
    virtual void PostEditChange();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();

    INT Index;
    BYTE unk_8[0x10];
    UObject *Outer;
    DWORD ObjectFlags;
    FName Name;
    UClass *Class;

    static UObject *StaticAllocateObject(UClass *Class, UObject *Outer, FName Name, DWORD Flags,
        UObject *Template, FOutputDevice *Error, UObject *Unused1, UObject *Unused2);
    static UClass *StaticLoadClass(UClass *BaseClass, UObject *InOuter, FName PackageName,
        FName GroupName, FName ObjectName, const TCHAR *Filename, DWORD LoadFlags,
        class UPackageMap *Sandbox);
    void ConditionalShutdownAfterError();
    // Destroys the object once: marks it, then calls its destroy function.
    UBOOL ConditionalDestroy()
    {
        if (Index != -1 && !(ObjectFlags & 0x00800000)) {
            ObjectFlags = (ObjectFlags & 0x7f7fffff) | 0x00800000;
            Destroy();
            return 1;
        }
        return 0;
    }
    void __stdcall SaveConfig(DWORD Flags, const TCHAR *Filename, UBOOL unk);
};

// The engine as the viewport calls it.
class UEngine : public UObject {
public:
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual UBOOL InputKey(UViewport *Viewport, INT Key, TCHAR Character);
    virtual UBOOL InputEvent(UViewport *Viewport, INT Key, INT Action, FLOAT Delta);
    virtual void Draw(UViewport *Viewport, UBOOL bBlit, BYTE *HitData, INT *HitSize);
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual INT EdGetCursor(UViewport *Viewport);
    virtual UBOOL KeepsCursorFree(UViewport *Viewport);

    BYTE unk_28[0x34 - 0x28];
    class UAudioSubsystem *Audio;
    class URenderDevice *RenDev;
};

// The object that turns key states into script input.
class UInput : public UObject {
public:
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void DirectAxis(INT Key, FLOAT Value, FLOAT DeltaSeconds);
    virtual void ReadInput(FLOAT DeltaSeconds, FOutputDevice &Ar);
    virtual void ResetInput();

    BYTE unk_28[0xd70 - 0x28];
    BYTE KeyDownTable[255];
    BYTE &KeyDown(INT Key)
    {
        return KeyDownTable[Key < 0 ? 0 : Key < 254 ? Key : 254];
    }
};

class UAudioSubsystem : public UObject, public FExec {
public:
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void SetViewport(UViewport *Viewport);
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual UViewport *GetViewport();
};

class URenderDevice : public UObject {
public:
    virtual void VirtualSlot22();
    virtual UBOOL Init();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual UBOOL SetRes(UViewport *Viewport, INT NewX, INT NewY, UBOOL bFullscreen, INT ColorBytes,
        UBOOL bSaveSize);
    virtual void Exit(UViewport *Viewport);
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void UpdateGamma(UViewport *Viewport);
    virtual void VirtualSlot34();

    BYTE unk_28[0x44 - 0x28];
    UBOOL unk_44;
    UBOOL unk_48;
    static UClass PrivateStaticClass;
};

// A window of the Window package; slots that nothing here calls keep their numbers.
class WWindow {
public:
    virtual void VirtualSlot0();
    virtual ~WWindow();
    virtual void Show(UBOOL bShow);
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5();
    virtual void VirtualSlot6();
    virtual void VirtualSlot7();
    virtual void VirtualSlot8();
    virtual void VirtualSlot9();
    virtual void VirtualSlot10();
    virtual void SetText(const TCHAR *Text);

    HWND hWnd;
    FName WindowName;
    _WORD ControlId, NextControlId;
    BITFIELD Destroyed : 1;
    BITFIELD unk_10_1 : 1;
    WWindow *OwnerWindow;
    class FNotifyHook *unk_18;
    DWORD unk_1c;
    TArray<WWindow *> Controls;
    UBOOL bShown;
    UINT unk_30;
    LONG unk_34;
    LONG unk_38;

    WWindow(FName InWindowName = NAME_None, WWindow *InOwnerWindow = 0)
        : hWnd(0), WindowName(InWindowName), ControlId(0), NextControlId(0x2000),
          Destroyed(0), unk_10_1(0), OwnerWindow(InOwnerWindow), unk_18(0), unk_1c(0),
          unk_38(0) {}
    // Destroys the window once: marks it, then calls its destroy function.
    void ConditionalDestroy()
    {
        if (!Destroyed) {
            Destroyed = 1;
            VirtualSlot5();
        }
    }
    FRect GetWindowRect(UBOOL bConvert = 1);
    void MoveWindow(FRect R, UBOOL bRepaint);
    void PerformCreateWindowEx(DWORD ExStyle, const TCHAR *WindowName, DWORD Style, INT X, INT Y,
        INT Width, INT Height, HWND Parent, HMENU Menu, HINSTANCE Instance);
    static WNDPROC RegisterWindowClass(const TCHAR *Name, UINT Style);
};

// Told when a property window changes or closes.
class FNotifyHook {
public:
    virtual void NotifyDestroy(void *Source);
};

// Engine.Player: 0x68 bytes
class UPlayer : public UObject, public FOutputDevice, public FExec {
public:
    virtual void ReadInput(FLOAT DeltaSeconds);

    AActor *Actor;
    UObject *Console;
    BITFIELD bWindowsMouseAvailable : 1;
    BITFIELD bShowWindowsMouse : 1;
    BITFIELD bSuspendPrecaching : 1;
    BITFIELD bIsChattingInLobby : 1;
    FLOAT WindowsMouseX;
    FLOAT WindowsMouseY;
    INT CurrentNetSpeed;
    INT ConfiguredInternetSpeed;
    INT ConfiguredLanSpeed;
    BYTE SelectedCursor;
    UObject *InteractionMaster;
    TArray<UObject *> LocalInteractions;
    UObject *GUIController;
};

// The script actor as far as the viewport reads it.
class AActor : public UObject {
public:
    BYTE unk_28[0x1a4 - 0x28];
    class ULevel *XLevel;
    BYTE unk_1a8[0x4f0 - 0x1a8];
    DWORD ShowFlags;
};

// Engine.Viewport: 0x190 bytes
class UViewport : public UPlayer {
public:
    UViewport();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual UBOOL Lock(BYTE *HitData, INT *HitSize);
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual INT SetField_c8(INT New);
    virtual void VirtualSlot38();
    virtual UBOOL ResizeViewport(DWORD BlitFlags, INT NewX, INT NewY, UBOOL bSaveSize);
    virtual void SetModeCursor();
    virtual void UpdateWindowFrame();
    virtual void OpenWindow(DWORD ParentWindow, UBOOL bTemporary, INT NewX, INT NewY, INT OpenX,
        INT OpenY);
    virtual void CloseWindow();
    virtual void UpdateInput(UBOOL bReset, FLOAT DeltaSeconds);
    virtual HWND GetWindow();
    virtual void VirtualSlot46();
    virtual void SetMouseCapture(UBOOL bCapture, UBOOL bClip, UBOOL bFocusOnly);
    virtual void Repaint(UBOOL bBlit);
    virtual void TryRenderDevice(FName PackageName, FName ClassName, INT NewX, INT NewY,
        UBOOL bFullscreen);
    virtual void GetKeyName(INT Key, FString &Out);

    UObject *Canvas;
    UInput *Input;
    URenderDevice *RenDev;
    BYTE unk_74[0x9c - 0x74];
    UBOOL unk_9c;
    INT SizeX;
    INT SizeY;
    BYTE unk_a8[0xb0 - 0xa8];
    FLOAT ScaleX;
    FLOAT ScaleY;
    INT ColorBytes;
    BYTE unk_bc[4];
    INT unk_c0;
    UBOOL bCurrent;
    INT Field_c8;
    BYTE unk_cc[4];
    FVector MousePosition;
    UBOOL bFullscreenOnly;
    BYTE unk_e0[0x138 - 0xe0];
    BYTE *ScreenPointer;
    INT ScreenStride;
    BYTE unk_140[0x190 - 0x140];

    virtual void Destroy();
};

// WinDrv.WindowsClient: UClient's members, then the driver's own
class UClient : public UObject {
public:
    UEngine *Engine;
    TArray<UWindowsViewport *> Viewports;
    BYTE unk_38[0x5c - 0x38];
    INT WindowedViewportX;
    INT WindowedViewportY;
    FLOAT MinDesiredFrameRate;
    INT FullscreenViewportX;
    INT FullscreenViewportY;
    BYTE unk_70[0x9c - 0x70];
    UViewport *CurrentViewport;
    BYTE unk_a0[0xa8 - 0xa0];

    UClient();
    virtual ~UClient();
    virtual void Init(UEngine *InEngine);
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void ShowViewportWindows(DWORD ShowFlags, INT DoShow);
    virtual void EnableViewportWindows(DWORD ShowFlags, INT DoEnable);
    virtual void Tick();
    virtual void VirtualSlot29();
    virtual UViewport *NewViewport(FName Name);
    virtual void MakeCurrent(UViewport *Viewport);
};
extern UClient *GClient;

struct FAccessibilityFlags {
    UINT Size;
    DWORD Flags;
};

// The three COM calls the driver makes on DirectInput and its devices, by slot.
struct FJoystickState {
    LONG X, Y, Z, RX, RY, RZ, Slider[2];
    DWORD Pov[4];
    BYTE Buttons[128];
    BYTE unk_b0[0x110 - 0xb0];
};
struct FDeviceObjectData {
    DWORD Offset;
    DWORD Data;
    DWORD unk_8;
    DWORD unk_c;
    DWORD unk_10;
};
// Called for each object of a device, and for each device; both return whether to go on.
typedef BOOL (__stdcall *FInputObjectCallback)(const void *Object, void *Context);
typedef BOOL (__stdcall *FInputDeviceCallback)(const void *Device, void *Context);
class FInputDevice {
public:
    virtual LONG __stdcall QueryInterface(const FGuid &Id, void **Result);
    virtual DWORD __stdcall AddRef();
    virtual DWORD __stdcall Release();
    virtual LONG __stdcall GetCapabilities(struct FInputCapabilities *Capabilities);
    virtual LONG __stdcall EnumObjects(FInputObjectCallback Callback, void *Context, DWORD Flags);
    virtual LONG __stdcall VirtualSlot5();
    virtual LONG __stdcall SetProperty(const FGuid &Id, const struct FInputProperty *Property);
    virtual LONG __stdcall Acquire();
    virtual LONG __stdcall Unacquire();
    virtual LONG __stdcall GetDeviceState(DWORD Size, void *Data);
    virtual LONG __stdcall GetDeviceData(DWORD Size, FDeviceObjectData *Data, DWORD *Count,
        DWORD Flags);
    virtual LONG __stdcall SetDataFormat(const struct FInputDataFormat *Format);
    virtual LONG __stdcall VirtualSlot12();
    virtual LONG __stdcall SetCooperativeLevel(HWND Window, DWORD Flags);
    virtual LONG __stdcall VirtualSlot14();
    virtual LONG __stdcall VirtualSlot15();
    virtual LONG __stdcall VirtualSlot16();
    virtual LONG __stdcall VirtualSlot17();
    virtual LONG __stdcall VirtualSlot18();
    virtual LONG __stdcall VirtualSlot19();
    virtual LONG __stdcall VirtualSlot20();
    virtual LONG __stdcall VirtualSlot21();
    virtual LONG __stdcall VirtualSlot22();
    virtual LONG __stdcall VirtualSlot23();
    virtual LONG __stdcall VirtualSlot24();
    virtual LONG __stdcall Poll();
};
class FInputInterface {
public:
    virtual LONG __stdcall QueryInterface(const FGuid &Id, void **Result);
    virtual DWORD __stdcall AddRef();
    virtual DWORD __stdcall Release();
    virtual LONG __stdcall CreateDevice(const FGuid &Id, FInputDevice **Device, void *Outer);
    virtual LONG __stdcall EnumDevices(DWORD Type, FInputDeviceCallback Callback, void *Context,
        DWORD Flags);
};

class UWindowsViewport : public UViewport {
public:
    UWindowsViewport();
    virtual void Destroy();
    virtual void ShutdownAfterError();
    virtual void ReadInput(FLOAT DeltaSeconds);
    virtual UBOOL Lock(BYTE *HitData, INT *HitSize);
    virtual UBOOL ResizeViewport(DWORD BlitFlags, INT NewX, INT NewY, UBOOL bSaveSize);
    virtual void SetModeCursor();
    virtual void UpdateWindowFrame();
    virtual void OpenWindow(DWORD ParentWindow, UBOOL bTemporary, INT NewX, INT NewY, INT OpenX,
        INT OpenY);
    virtual void CloseWindow();
    virtual void UpdateInput(UBOOL bReset, FLOAT DeltaSeconds);
    virtual void SetMouseCapture(UBOOL bCapture, UBOOL bClip, UBOOL bFocusOnly);
    virtual void Repaint(UBOOL bBlit);
    virtual void TryRenderDevice(FName PackageName, FName ClassName, INT NewX, INT NewY,
        UBOOL bFullscreen);
    virtual void GetKeyName(INT Key, FString &Out);

    WWindow *Window;
    INT Status;
    HWND ParentWindow;
    BYTE unk_19c[4];
    INT HoldCount;
    DWORD BlitFlags;
    UBOOL bBorderRemoved;
    UBOOL Captured;
    UBOOL bInputContext;
    INT PovKey;
    POINT SavedCursor;
    FRect SavedWindowRect;
    INT SavedCaps;
    HCURSOR Cursors[7];

    void SetTopness();
    UBOOL CauseInputEvent(INT Key, INT Action, FLOAT Delta);
    INT GetNumberPadKey(INT Key, LONG lParam);
    LONG ViewportWndProc(UINT Message, UINT wParam, LONG lParam);
    void SetDisplaySize();
    void ToggleFullscreen();
    UClient *GetOuterUClient() const { return (UClient *)Outer; }
    class UWindowsClient *GetOuterUWindowsClient() const { return (UWindowsClient *)Outer; }

    static FInputInterface *DirectInput;
    static FInputDevice *Mouse;
    static FInputDevice *Joystick;
    static BYTE JoystickKeys[255];
    static struct FInputCapabilities JoystickCapabilities;
    static BOOL __stdcall EnumJoysticks(const void *Device, void *Context);
    static BOOL __stdcall EnumJoystickAxes(const void *Object, void *Context);
    static UClass PrivateStaticClass;
    void *operator new(unsigned int Size, void *Place) { return Place; }
    void *operator new(unsigned int Size, UObject *Outer, FName Name, DWORD Flags = 0)
    {
        return StaticAllocateObject(&PrivateStaticClass, Outer, Name, Flags, 0, GError, 0, 0);
    }
};

class UWindowsClient : public UClient, public FNotifyHook {
public:
    UWindowsClient();
    virtual ~UWindowsClient();
    virtual void Destroy();
    virtual void ShutdownAfterError();
    virtual void Init(UEngine *InEngine);
    virtual void ShowViewportWindows(DWORD ShowFlags, INT DoShow);
    virtual void EnableViewportWindows(DWORD ShowFlags, INT DoEnable);
    virtual void Tick();
    virtual UViewport *NewViewport(FName Name);
    virtual void MakeCurrent(UViewport *Viewport);
    virtual void NotifyDestroy(void *Source);

    UBOOL UseJoystick;
    BYTE unk_b0[4];
    FAccessibilityFlags StickyKeys;
    INT ScreenSaverActive;
    UBOOL bInMenuLoop;
    UBOOL ConfigReturnFullscreen;
    BYTE unk_c8[0xe0 - 0xc8];
    WWindow *ConfigProperties;
    ATOM HotKeyAltEsc;
    ATOM HotKeyAltTab;
    ATOM HotKeyCtrlEsc;
    ATOM HotKeyCtrlTab;
};

#endif // VERSUS_WINDOWS_VIEWPORT_H
