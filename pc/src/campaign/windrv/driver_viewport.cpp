// driver_viewport.cpp -- UWindowsViewport: the window of a player, its mouse, joystick and keys
#include "../core/containers.h"
#include "driver_client.h"
#include "windrv_globals.h"
#include "../core/app_exit.h"
#include "../core/app_memory.h"
#include "../core/align.h"
#include "../core/compiled_out_check.h"
#include "../core/config_cache.h"
#include "../core/app_strings.h"
#include "../core/app_text.h"
#include "../core/platform_windows.h"
#include "../object/object_enums.h"
#include "../render/render_device.h"
#include "../sound/audio_subsystem.h"
#include "../window/property_window.h"
#include "../window/window_resources.h"

// What SystemParametersInfo is asked for.
#define SPI_GETFILTERKEYS 0x32
#define SPI_SETFILTERKEYS 0x33
#define SPI_GETTOGGLEKEYS 0x34
#define SPI_SETTOGGLEKEYS 0x35
#define SPI_GETSTICKYKEYS 0x3a
#define SPI_SETSTICKYKEYS 0x3b
#define ACCESSIBILITY_ON 1                  // the bit that is set while the user wants the help

// The keys that the driver reports beside those of Windows
#define JOYSTICK_DEAD_ZONE 0.2

// The places of the mouse's buttons and axes in its events
enum {
    MOUSE_X = 0,
    MOUSE_Y = 4,
    MOUSE_Wheel = 8,
    MOUSE_Left = 12,
    MOUSE_Right = 13,
    MOUSE_Middle = 14
};

#define JOYSTICK_AXIS_SCALE (1.f / 32768.f)
#define VK_CAPITAL 0x14
#define VK_NUMLOCK 0x90
#define VK_SCROLL 0x91

extern "C" double __cdecl fabs(double Value);

void LogNothing(const TCHAR *Format, ...);                 // 0x5bab0, does nothing in this build; the name is invented

extern "C" __declspec(dllimport) int __stdcall MessageBoxW(HWND Window, const TCHAR *Text, const TCHAR *Caption, UINT Type);

// Whether the input goes through the network or a recording. The name is invented.
inline UBOOL IsInputShared(UEngine *Engine)
{
    return Engine->IsOnlineGame() || Engine->bRecordReplay;
}

// Whether a key was down when the input was read last. The name is invented.
inline UBOOL IsKeyHeld(UInput *Input, INT Key)
{
    return Input->KeyState[Clamp(Key, 0, INPUT_KEY_COUNT - 1)] & KEYSTATE_Down;
}

// UWindowsViewport::ShutdownAfterError (0x3c1650)
void UWindowsViewport::ShutdownAfterError()
{
    if (Window->hWnd)
        DestroyWindow(Window->hWnd);
    UObject::ShutdownAfterError();
}

// UWindowsViewport::CloseWindow (0x3c1670)
void UWindowsViewport::CloseWindow()
{
    if (Window->hWnd && Status == VIEWPORT_Open) {
        Status = VIEWPORT_Closing;
        DestroyWindow(Window->hWnd);
    }
}

// UWindowsViewport::IsFullscreen (0x3c1700)
UBOOL UWindowsViewport::IsFullscreen()
{
    if (BlitFlags & BLIT_Fullscreen)
        return 1;
    return 0;
}

// UWindowsViewport::IsKeyDown (0x3c1710)
UBOOL UWindowsViewport::IsKeyDown(INT Key)
{
    return GetAsyncKeyState(Key) & 0x8000;
}

// UWindowsViewport::GetWindow (0x3c1730)
void *UWindowsViewport::GetWindow()
{
    return Window->hWnd;
}

// UWindowsViewport::VirtualSlot46 (0x3c1740)
INT UWindowsViewport::VirtualSlot46(INT Command)
{
    if (Window->hWnd)
        return ::ShowWindow(Window->hWnd, Command);
    return 0;
}

// UWindowsViewport::VirtualSlot48 (0x3c1770)
void UWindowsViewport::VirtualSlot48(INT New)
{
    unk_288 = New;
}

// UWindowsViewport::VirtualSlot47 (0x3c1780)
INT UWindowsViewport::VirtualSlot47()
{
    return unk_288;
}

// UWindowsViewport::VirtualSlot50 (0x3c1790)
void UWindowsViewport::VirtualSlot50(INT New)
{
    unk_28c = New;
}

// UWindowsViewport::VirtualSlot49 (0x3c17a0)
INT UWindowsViewport::VirtualSlot49()
{
    return unk_28c;
}

// UWindowsViewport::VirtualSlot52 (0x3c17b0)
void UWindowsViewport::VirtualSlot52(INT New)
{
    unk_290 = New;
}

// UWindowsViewport::VirtualSlot51 (0x3c17c0)
INT UWindowsViewport::VirtualSlot51()
{
    return unk_290;
}

// UWindowsViewport::VirtualSlot54 (0x3c17d0)
void UWindowsViewport::VirtualSlot54(INT New)
{
    unk_294 = New;
}

// UWindowsViewport::VirtualSlot53 (0x3c17e0)
INT UWindowsViewport::VirtualSlot53()
{
    return unk_294;
}

// UWindowsViewport::VirtualSlot55 (0x3c17f0)
INT UWindowsViewport::VirtualSlot55()
{
    return 1;
}

// UWindowsViewport::VirtualSlot56 (0x3c1800)
INT UWindowsViewport::VirtualSlot56()
{
    return 1;
}

// UWindowsViewport::SendJoystickAxis (0x3c1810): reports where an axis stands. Nothing calls it. The name is
// invented.
void UWindowsViewport::SendJoystickAxis(FLOAT Value, INT Key, FLOAT Scale, UBOOL bDeadZone)
{
    Value = Value / 32768.0;
    if (bDeadZone) {
        if (Value > JOYSTICK_DEAD_ZONE)
            Value = (Value - JOYSTICK_DEAD_ZONE) * 1.25;
        else if (Value < -JOYSTICK_DEAD_ZONE)
            Value = (Value + JOYSTICK_DEAD_ZONE) * 1.25;
        else
            Value = 0.f;
    }
    VirtualSlot30(Key, IST_Axis, Value * Scale);
}

// UWindowsViewport::ReadMouse (0x3c1880): reports what the mouse has done since the last time. The name is invented.
void UWindowsViewport::ReadMouse()
{
    FInputEvent Event;
    DWORD Count = 1;
    HRESULT Result = GMouseDevice->GetDeviceData(sizeof(Event), &Event, &Count, 0);
    while (Result != INPUT_LOST) {
        if (FAILED(Result) || !Count)
            return;
        if (Event.Offset == MOUSE_Left) {
            VirtualSlot30(IK_LeftMouse, Event.Data & 0x80 ? IST_Press : IST_Release, 1.f);
        } else if (Event.Offset == MOUSE_Right) {
            VirtualSlot30(IK_RightMouse, Event.Data & 0x80 ? IST_Press : IST_Release, 1.f);
        } else if (Event.Offset == MOUSE_Middle) {
            VirtualSlot30(IK_MiddleMouse, Event.Data & 0x80 ? IST_Press : IST_Release, 1.f);
        } else if (Event.Offset == MOUSE_X) {
            VirtualSlot30(IK_MouseX, IST_Axis, (INT)Event.Data);
        } else if (Event.Offset == MOUSE_Y) {
            VirtualSlot30(IK_MouseY, IST_Axis, (INT)Event.Data);
        } else if (Event.Offset == MOUSE_Wheel) {
            VirtualSlot30(IK_MouseW, IST_Axis, (INT)Event.Data);
            VirtualSlot30((INT)Event.Data > 0 ? IK_MouseWheelUp : IK_MouseWheelDown, IST_Press, 1.f);
            VirtualSlot30((INT)Event.Data > 0 ? IK_MouseWheelUp : IK_MouseWheelDown, IST_Release, 1.f);
        }
        Count = 1;
        Result = GMouseDevice->GetDeviceData(sizeof(Event), &Event, &Count, 0);
    }
    GMouseDevice->Acquire();
}

// UWindowsViewport::Unlock (0x3c1a80)
void UWindowsViewport::Unlock()
{
    UViewport::Unlock();
}

// UWindowsViewport::VirtualSlot69 (0x3c1a90): the state of a key, as Windows gives it or only whether it is down
INT UWindowsViewport::VirtualSlot69(INT Key, INT Option2)
{
    SHORT State = GetAsyncKeyState(Key);
    if (!Option2)
        return State;
    return State & 0xfff0;
}

// UWindowsViewport::VirtualSlot31 (0x3c1ac0): throws away the input that waits: all, the movement of the mouse or
// the keys
void UWindowsViewport::VirtualSlot31(INT Option)
{
    MSG Message;
    switch (Option) {
    case 2:
        while (PeekMessageX(&Message, Window->hWnd, WM_KEYFIRST, WM_KEYLAST, PM_REMOVE))
            ;
        break;
    case 1:
        while (PeekMessageX(&Message, Window->hWnd, WM_MOUSEMOVE, WM_MOUSEMOVE, PM_REMOVE))
            ;
        break;
    case 0:
        while (PeekMessageX(&Message, Window->hWnd, WM_KEYFIRST, WM_KEYLAST, PM_REMOVE))
            ;
        while (PeekMessageX(&Message, Window->hWnd, WM_MOUSEFIRST, WM_MOUSELAST, PM_REMOVE))
            ;
        break;
    }
}

// UWindowsViewport::StartJoysticks (0x3c1f50). The name is invented.
void UWindowsViewport::StartJoysticks(DWORD CooperativeFlags)
{
    GetClient()->JoystickMgr->Init(CooperativeFlags);
}

// UWindowsViewport::Destroy (0x3c1f60)
void UWindowsViewport::Destroy()
{
    if (!GIsEditor) {
        GetClient()->JoystickMgr->ReleaseDevices();
        if (GMouseDevice) {
            GMouseDevice->Unacquire();
            GMouseDevice->Release();
            GMouseDevice = 0;
        }
        if (GKeyboardDevice) {
            GKeyboardDevice->Unacquire();
            GKeyboardDevice->Release();
            GKeyboardDevice = 0;
        }
        GDirectInput->Release();
        GDirectInput = 0;
    }
    UViewport::Destroy();
    if (BlitFlags & BLIT_Temporary)
        GMalloc->Free(ScreenPointer);
    Window->MaybeDestroy();
    delete Window;
    Window = 0;
}

// UWindowsViewport::Repaint (0x3c2030): in the game each player has a picture of its own, and the last one shows it.
void UWindowsViewport::Repaint(UBOOL bBlit)
{
    if (RenDev)
        RenDev->FlushAllResources();
    if (GIsEditor) {
        GetClient()->Engine->Draw(this, bBlit, 0, 0, 0);
    } else {
        for (INT i = 1; i <= InputSelector->GetPlayerCount(); i++) {
            APlayerController *Controller = InputSelector->GetController(i);
            if (Controller) {
                GetClient()->Engine->Draw(this, !Controller->bRemote, 0, 0, Controller->bRemote);
            }
        }
    }
}

// UWindowsViewport::SetModeCursor (0x3c20d0): the engine says which cursor its editing mode wants. The numbers are the
// engine's; no table names them.
void UWindowsViewport::SetModeCursor()
{
    if (!GIsEditor) {
        SetCursor(LoadCursorX(0, IDC_ARROW));
        return;
    }
    if (GIsSlowTask) {
        SetCursor(LoadCursorX(0, IDC_WAIT));
        return;
    }
    HCURSOR Cursor;
    switch (GetClient()->Engine->EdGetCursor(this)) {
    case 2:
        Cursor = LoadCursorX(hInstance, MAKEINTRESOURCE(101));
        break;
    case 5:
        Cursor = LoadCursorX(hInstance, MAKEINTRESOURCE(104));
        break;
    case 8:
        Cursor = LoadCursorX(hInstance, MAKEINTRESOURCE(105));
        break;
    case 18:
        Cursor = LoadCursorX(hInstance, MAKEINTRESOURCE(123));
        break;
    case 11:
        Cursor = LoadCursorX(hInstance, MAKEINTRESOURCE(113));
        break;
    case 13:
        Cursor = LoadCursorX(hInstance, MAKEINTRESOURCE(115));
        break;
    case 14:
        Cursor = LoadCursorX(hInstance, MAKEINTRESOURCE(114));
        break;
    case 25:
        Cursor = LoadCursorX(hInstance, MAKEINTRESOURCE(124));
        break;
    case 37:
        Cursor = LoadCursorX(hInstance, MAKEINTRESOURCE(124));
        break;
    case 24:
        Cursor = LoadCursorX(hInstance, MAKEINTRESOURCE(125));
        break;
    case 26:
        Cursor = LoadCursorX(hInstance, MAKEINTRESOURCE(126));
        break;
    case 27:
        Cursor = LoadCursorX(hInstance, MAKEINTRESOURCE(122));
        break;
    case 28:
        switch (GetClient()->Engine->VirtualSlot48()) {
        case 0:
            Cursor = LoadCursorX(hInstance, MAKEINTRESOURCE(129));
            break;
        case 1:
            Cursor = LoadCursorX(hInstance, MAKEINTRESOURCE(131));
            break;
        case 2:
            Cursor = LoadCursorX(hInstance, MAKEINTRESOURCE(132));
            break;
        case 3:
            Cursor = LoadCursorX(hInstance, MAKEINTRESOURCE(133));
            break;
        case 4:
            Cursor = LoadCursorX(hInstance, MAKEINTRESOURCE(134));
            break;
        case 5:
            Cursor = LoadCursorX(hInstance, MAKEINTRESOURCE(113));
            break;
        case 6:
            Cursor = LoadCursorX(hInstance, MAKEINTRESOURCE(115));
            break;
        case 7:
            Cursor = LoadCursorX(hInstance, MAKEINTRESOURCE(114));
            break;
        case 8:
            Cursor = LoadCursorX(hInstance, MAKEINTRESOURCE(135));
            break;
        case 9:
            Cursor = LoadCursorX(hInstance, MAKEINTRESOURCE(136));
            break;
        case 10:
            Cursor = LoadCursorX(hInstance, MAKEINTRESOURCE(137));
            break;
        case 11:
            Cursor = LoadCursorX(hInstance, MAKEINTRESOURCE(117));
            break;
        default:
            Cursor = LoadCursorX(hInstance, MAKEINTRESOURCE(127));
            break;
        }
        break;
    case 31:
        Cursor = LoadCursorX(hInstance, MAKEINTRESOURCE(130));
        break;
    case 33:
        Cursor = LoadCursorX(hInstance, MAKEINTRESOURCE(138));
        break;
    case 0:
    case 1:
    case 21:
    case 22:
    case 29:
    case 32:
    case 50:
        Cursor = LoadCursorX(0, IDC_CROSS);
        break;
    case 40:
        Cursor = LoadCursorX(hInstance, MAKEINTRESOURCE(130));
        break;
    case 19:
    case 20:
        Cursor = LoadCursorX(0, IDC_ARROW);
        break;
    default:
        Cursor = LoadCursorX(0, IDC_ARROW);
        break;
    }
    SetCursor(Cursor);
}

// UWindowsViewport::VirtualSlot30 (0x3c28b0): tells the engine of an input event
UBOOL UWindowsViewport::VirtualSlot30(INT Key, INT Action, FLOAT Delta)
{
    if (!IsInputShared(GetClient()->Engine))
        return GetClient()->Engine->InputEvent(this, Key, Action, Delta);
    Input->bSendsInput = 1;
    GetClient()->Engine->InputEvent(this, Key, Action, Delta);
    Input->bSendsInput = 0;
    return 1;
}

// UWindowsViewport::SetMouseCapture (0x3c2930): hides the cursor and keeps it, or gives it back
void UWindowsViewport::SetMouseCapture(UBOOL bCapture, UBOOL bClip, UBOOL bFocusOnly)
{
    bWindowsMouseAvailable = !bCapture;
    if (bFocusOnly && Window->hWnd != GetFocus())
        return;
    bClip |= bCapture;
    RECT Area;
    GetClientRect(Window->hWnd, &Area);
    MapWindowPoints(Window->hWnd, 0, (POINT *)&Area, 2);
    if (bCapture) {
        if (SavedCursor.x == -1) {
            HWND Foreground = GetForegroundWindow();
            UBOOL bAttach = Foreground == Window->hWnd;
            if (bAttach)
                AttachThreadInput(GetWindowThreadProcessId(Foreground, 0), GetCurrentThreadId(), 1);
            SetForegroundWindow(Window->hWnd);
            SetActiveWindow(Window->hWnd);
            if (bAttach)
                AttachThreadInput(GetWindowThreadProcessId(Foreground, 0), GetCurrentThreadId(), 0);
            GetCursorPos(&SavedCursor);
            MousePosition = FVector(SavedCursor.x, SavedCursor.y, 0);
            if (!GetClient()->Engine->KeepsCursorFree(this))
                SetCursorPos((Area.left + Area.right) / 2, (Area.top + Area.bottom) / 2);
            SetCapture(Window->hWnd);
            while (ShowCursor(0) >= 0)
                ;
        }
    } else {
        if (!(BlitFlags & BLIT_Fullscreen))
            SetCapture(0);
        if (SavedCursor.x != -1) {
            if (!GetClient()->Engine->KeepsCursorFree(this))
                SetCursorPos(SavedCursor.x, SavedCursor.y);
            SavedCursor.x = -1;
            while (ShowCursor(1) < 0)
                ;
        }
    }
    ClipCursor(bClip ? &Area : 0);
    Captured = bCapture;
}

// UWindowsViewport::TryRenderDevice (0x3c2c50): uses the engine's device or makes a new one of the class
void UWindowsViewport::TryRenderDevice(const TCHAR *ClassName, INT NewX, INT NewY, UBOOL bFullscreen)
{
    if (RenDev && RenDev != GetClient()->Engine->GRenDev) {
        RenDev->CloseViewport(this);
        delete RenDev;
        RenDev = 0;
    }
    HWND Foreground = GetForegroundWindow();
    UBOOL bAttach = Foreground == Window->hWnd;
    if (bAttach)
        AttachThreadInput(GetWindowThreadProcessId(Foreground, 0), GetCurrentThreadId(), 1);
    SetForegroundWindow(Window->hWnd);
    SetActiveWindow(Window->hWnd);
    if (bAttach)
        AttachThreadInput(GetWindowThreadProcessId(Foreground, 0), GetCurrentThreadId(), 0);
    UWindowsClient *Client = GetClient();
    if (NewX == -1)
        NewX = bFullscreen ? Client->FullscreenViewportX : Client->WindowedViewportX;
    if (NewY == -1)
        NewY = bFullscreen ? Client->FullscreenViewportY : Client->WindowedViewportY;
    UClass *DeviceClass = UObject::StaticLoadClass(URenderDevice::StaticClass(), 0, ClassName, 0, 0, 0);
    if (DeviceClass) {
        HoldCount++;
        if (DeviceClass == GetClient()->Engine->GRenDev->GetClass()) {
            RenDev = GetClient()->Engine->GRenDev;
            if (GetClient()->Engine->bMultiplayer && !GetClient()->Engine->bOnline)
                GetClient()->Viewports(1)->RenDev = RenDev;
        } else {
            RenDev = ConstructObject<URenderDevice>(DeviceClass, this);
            RenDev->Init();
        }
        if (!RenDev->SetRes(this, NewX, NewY, bFullscreen, 0)) {
            if (RenDev != GetClient()->Engine->GRenDev)
                delete RenDev;
            RenDev = 0;
        }
        HoldCount--;
    }
}

// UWindowsViewport::SetDisplaySize (0x3c2e30): back to the window. The name is that of Versus.
void UWindowsViewport::SetDisplaySize()
{
    UWindowsClient *Client = GetClient();
    if (RenDev && RenDev->unk_48)
        TryRenderDevice(L"ini:Engine.Engine.WindowedRenderDevice", -1, -1, 0);
    else if (RenDev && (BlitFlags & BLIT_Direct3D))
        RenDev->SetRes(this, Client->WindowedViewportX, Client->WindowedViewportY, 0, 0);
    else if (RenDev && (BlitFlags & 0x80))
        RenDev->SetRes(this, -1, -1, 0, 0);
    UpdateWindowFrame();
}

// UWindowsViewport::ToggleFullscreen (0x3c2eb0)
void UWindowsViewport::ToggleFullscreen()
{
    if (GetClient()->Engine->bMultiplayer)
        return;
    if (BlitFlags & BLIT_Fullscreen) {
        SetDisplaySize();
        SetMouseCapture(1, 1, 0);
    } else if (!(Actor->ShowFlags & 0x200)) {
        TryRenderDevice(L"ini:Engine.Engine.GameRenderDevice", -1, -1, 1);
        if (!RenDev)
            TryRenderDevice(L"ini:Engine.Engine.WindowedRenderDevice", -1, -1, 1);
        if (!RenDev)
            TryRenderDevice(L"ini:Engine.Engine.WindowedRenderDevice", -1, -1, 0);
    }
}

// UWindowsViewport::VirtualSlot62 (0x3c2f80): takes the bindings of the current joystick into the player's input
void UWindowsViewport::VirtualSlot62()
{
    UWindowsClient *Client = GetClient();
    UInput *PlayerInput = InputSelector->GetInputAt(0);
    if (Client && Client->JoystickMgr && Client->JoystickMgr->HasCurrentJoystick()) {
        FJoystick &Joystick = Client->JoystickMgr->GetCurrent();
        for (INT Key = IK_Joy1; Key - IK_Joy1 < Joystick.Buttons.Num() && Key <= IK_Joy16; Key++)
            PlayerInput->Bindings[Key] = Joystick.Buttons(Key - IK_Joy1);
        PlayerInput->Bindings[IK_DPadUp] = Joystick.DPadUp;
        PlayerInput->Bindings[IK_DPadDown] = Joystick.DPadDown;
        PlayerInput->Bindings[IK_DPadLeft] = Joystick.DPadLeft;
        PlayerInput->Bindings[IK_DPadRight] = Joystick.DPadRight;
    } else {
        for (INT i = 0; i < JOYSTICK_BUTTONS; i++)
            PlayerInput->Bindings[IK_Joy1 + i] = L"";
        PlayerInput->Bindings[IK_DPadUp] = L"";
        PlayerInput->Bindings[IK_DPadDown] = L"";
        PlayerInput->Bindings[IK_DPadLeft] = L"";
        PlayerInput->Bindings[IK_DPadRight] = L"";
    }
}

// UWindowsViewport::Exec (0x3c3210)
UBOOL UWindowsViewport::Exec(const TCHAR *Cmd, FOutputDevice &Ar)
{
    if (UViewport::Exec(Cmd, Ar))
        return 1;
    if (ParseCommand(&Cmd, L"SETRES")) {
        INT X = appAtoi(Cmd);
        const TCHAR *CmdTemp = appStrchr(Cmd, 'x') ? appStrchr(Cmd, 'x') + 1 : appStrchr(Cmd, 'X') ? appStrchr(Cmd, 'X') + 1 : L"";
        INT Y = appAtoi(CmdTemp);
        Cmd = CmdTemp;
        CmdTemp = appStrchr(Cmd, 'x') ? appStrchr(Cmd, 'x') + 1 : appStrchr(Cmd, 'X') ? appStrchr(Cmd, 'X') + 1 : L"";
        if (X && Y) {
            HoldCount++;
            RenDev->ForceSetRes = 1;
            UBOOL Result = RenDev->SetRes(this, X, Y, IsFullscreen(), 0);
            RenDev->ForceSetRes = 0;
            HoldCount--;
            if (!Result)
                SetDisplaySize();
        }
        return 1;
    }
    return 0;
}

// UWindowsViewport::SendStickAsPad (0x3c3380): turns the stick into four keys. The name is invented.
void UWindowsViewport::SendStickAsPad(FLOAT Forward, FLOAT Strafe, BYTE *ProcessedKeys, DOUBLE Time)
{
    UBOOL bDown = 0;
    UBOOL bShared = IsInputShared(GetClient()->Engine);
    for (INT Key = IK_AnalogUp; Key <= IK_AnalogRight; Key++) {
        switch (Key) {
        case IK_AnalogUp:
            bDown = Forward > Input->AnalogThreshold;
            break;
        case IK_AnalogDown:
            bDown = Forward < -Input->AnalogThreshold;
            break;
        case IK_AnalogLeft:
            bDown = Strafe < -Input->AnalogThreshold;
            break;
        case IK_AnalogRight:
            bDown = Strafe > Input->AnalogThreshold;
            break;
        }
        if (!IsKeyHeld(Input, Key) && bDown) {
            VirtualSlot30(Key, IST_Press, 1.f);
            if (!bShared) {
                Input->RepeatedKey = Key;
                Input->NextRepeatTime = Time + Input->FirstRepeatDelay;
            }
        } else if (IsKeyHeld(Input, Key) && !bDown) {
            VirtualSlot30(Key, IST_Release, 1.f);
            if (!bShared) {
                Input->RepeatedKey = 0;
                Input->NextRepeatTime = 0.0;
            }
        }
        ProcessedKeys[Key] = 1;
    }
}

// UWindowsViewport::SendKey (0x3c3500): reports a key that has gone down or up. The name is invented.
void UWindowsViewport::SendKey(INT Key, UBOOL bDown, BYTE *ProcessedKeys, DOUBLE Time)
{
    UBOOL bShared = IsInputShared(GetClient()->Engine);
    if (!IsKeyHeld(Input, Key) && bDown) {
        VirtualSlot30(Key, IST_Press, 1.f);
        if (!bShared) {
            Input->RepeatedKey = Key;
            Input->NextRepeatTime = Time + Input->FirstRepeatDelay;
        }
    } else if (IsKeyHeld(Input, Key) && !bDown) {
        VirtualSlot30(Key, IST_Release, 1.f);
        if (!bShared) {
            Input->RepeatedKey = 0;
            Input->NextRepeatTime = 0.0;
        }
    }
    ProcessedKeys[Key] = 1;
}

// UWindowsViewport::SendKeys (0x3c3610): compares the keyboard with what the input knows. The name is invented.
void UWindowsViewport::SendKeys(UBOOL bReset, BYTE *ProcessedKeys)
{
    UBOOL bShared = IsInputShared(GetClient()->Engine);
    UBOOL bFocused = bReset && GetFocus() == Window->hWnd;
    for (INT i = 0; i < 256; i++) {
        if (!ProcessedKeys[i]) {
            if (!IsKeyHeld(Input, i)) {
                if (bFocused && (GetKeyState(i) & 0x8000)) {
                    VirtualSlot30(i, IST_Press, 1.f);
                    if (!bShared) {
                        Input->RepeatedKey = i;
                        Input->NextRepeatTime = CurrentTime + Input->FirstRepeatDelay;
                    }
                }
            } else if (!(GetKeyState(i) & 0x8000)) {
                VirtualSlot30(i, IST_Release, 1.f);
                if (!bShared) {
                    Input->RepeatedKey = 0;
                    Input->NextRepeatTime = 0.0;
                }
            }
        }
    }
}

// UWindowsViewport::VirtualSlot38 (0x3c52c0): changes the size of the window before the render device exists or while it
// is reset
UBOOL UWindowsViewport::VirtualSlot38(DWORD NewBlitFlags, INT NewX, INT NewY)
{
    UWindowsClient *Client = GetClient();
    unk_298 = 0;
    if (RenDev && RenDev->unk_48 && !(NewBlitFlags & BLIT_Fullscreen)) {
        if (!(ObjectFlags & RF_Destroyed))
            TryRenderDevice(L"ini:Engine.Engine.WindowedRenderDevice", -1, -1, 0);
        return 0;
    }

    UViewport *SavedViewport = 0;
    if (Client->Engine->Audio && !GIsEditor && !(ObjectFlags & RF_Destroyed))
        SavedViewport = Client->Engine->Audio->GetViewport();

    FRect WindowRect = SavedWindowRect;
    if (Window->hWnd && !(BlitFlags & BLIT_Fullscreen) && !(NewBlitFlags & BLIT_NoWindowChange))
        WindowRect = Window->GetWindowRect();

    INT Width = NewX != -1 ? NewX
        : NewBlitFlags & BLIT_Fullscreen ? Client->FullscreenViewportX
                                         : Client->WindowedViewportX;
    INT Height = NewY != -1 ? NewY
        : NewBlitFlags & BLIT_Fullscreen ? Client->FullscreenViewportY
                                         : Client->WindowedViewportY;
    Width = Align(Width, 2);

    if ((NewBlitFlags & BLIT_Fullscreen) && !(BlitFlags & BLIT_Fullscreen)) {
        SavedWindowRect = WindowRect;
        SavedCaps = unk_ac;
        if (Client->ConfigProperties) {
            Client->ConfigReturnFullscreen = 0;
            DestroyWindow(Client->ConfigProperties->hWnd);
        }
        HoldCount++;
        SendMessageX(Window->hWnd, WM_SETREDRAW, 0, 0);
        SetMenu(Window->hWnd, 0);
        if (!GIsEditor) {
            SetWindowLongX(Window->hWnd, GWL_STYLE,
                           GetWindowLongX(Window->hWnd, GWL_STYLE) & ~(WS_CAPTION | WS_THICKFRAME));
            bBorderRemoved = 1;
        }
        SendMessageX(Window->hWnd, WM_SETREDRAW, 1, 0);
        HoldCount--;
        VirtualSlot35(1);
        SetMouseCapture(1, 1, 0);
        RegisterHotKey(Window->hWnd, Client->HotKeyAltEsc, MOD_ALT, VK_ESCAPE);
        RegisterHotKey(Window->hWnd, Client->HotKeyCtrlEsc, MOD_CONTROL, VK_ESCAPE);
        RegisterHotKey(Window->hWnd, Client->HotKeyCtrlTab, MOD_CONTROL, VK_TAB);
    } else {
        FRect Area(0, 0, Width, Height);
        AdjustWindowRect(Area, GetWindowLongX(Window->hWnd, GWL_STYLE), 0);
        if (bBorderRemoved) {
            HoldCount++;
            SetWindowLongX(Window->hWnd, GWL_STYLE,
                           GetWindowLongX(Window->hWnd, GWL_STYLE) | WS_CAPTION | WS_THICKFRAME);
            HoldCount--;
        }
        if (!(Actor->ShowFlags & SHOW_ChildWindow)) {
            unk_298 = 1;
            HoldCount++;
            SetWindowPos(Window->hWnd, 0, 50, 50, Area.Width(), Area.Height(), SWP_FRAMECHANGED);
            HoldCount--;
        }
        SetMouseCapture(0, 0, 0);
        VirtualSlot35(0);
    }

    UpdateWindowFrame();
    UpdateWindow(Window->hWnd);
    BlitFlags = NewBlitFlags & ~BLIT_NoWindowChange;
    SizeX = Width;
    SizeY = Height;
    if (Client->Engine->Audio && SavedViewport && SavedViewport != Client->Engine->Audio->GetViewport())
        Client->Engine->Audio->SetViewport(SavedViewport);
    if (!(NewBlitFlags & BLIT_NoWindowChange) && RenDev && !GIsEditor) {
        if (NewBlitFlags & BLIT_Fullscreen) {
            if (Width && Height) {
                Client->FullscreenViewportX = Width;
                Client->FullscreenViewportY = Height;
            }
        } else {
            if (Width && Height) {
                Client->WindowedViewportX = Width;
                Client->WindowedViewportY = Height;
            }
        }
        Client->SaveConfig();
    }
    VirtualSlot48(1);
    return 1;
}

// UWindowsViewport::VirtualSlot63 (0x3c57b0): gives the bindings of the player's input to the current joystick
void UWindowsViewport::VirtualSlot63()
{
    UWindowsClient *Client = GetClient();
    UInput *PlayerInput = InputSelector->GetInputAt(0);
    if (Client && Client->JoystickMgr && Client->JoystickMgr->HasCurrentJoystick()) {
        FJoystick *Joystick = Client->JoystickMgr->GetCurrentPointer();
        for (INT Key = IK_Joy1; Key - IK_Joy1 < Joystick->Buttons.Num() && Key <= IK_Joy16; Key++)
            Joystick->Buttons(Key - IK_Joy1) = PlayerInput->Bindings[Key];
        Joystick->DPadUp = PlayerInput->Bindings[IK_DPadUp];
        Joystick->DPadDown = PlayerInput->Bindings[IK_DPadDown];
        Joystick->DPadLeft = PlayerInput->Bindings[IK_DPadLeft];
        Joystick->DPadRight = PlayerInput->Bindings[IK_DPadRight];
        Client->JoystickMgr->SaveCurrent();
    }
}

// UWindowsViewport::SendJoystickButtons (0x3c58a0). The name is invented.
void UWindowsViewport::SendJoystickButtons(FJoystick *Joystick, FInputJoystickState *State, BYTE *ProcessedKeys,
                                           DOUBLE Time)
{
    INT i;
    for (i = 0; i < (INT)Joystick->Capabilities.unk_10 && i < JOYSTICK_BUTTONS; i++)
        SendKey(IK_Joy1 + i, State->Buttons[i] & 0x80, ProcessedKeys, Time);
    for (i++; i < JOYSTICK_BUTTONS; i++)
        ProcessedKeys[IK_Joy1 + i] = 1;
    for (INT Key = IK_DPadUp; Key <= IK_DPadRight; Key++) {
        UBOOL bDown = Joystick->IsDPadPressed(State, Key);
        SendKey(Key, bDown, ProcessedKeys, Time);
    }
    LONG Value;
    if (Joystick->GetFire(State, &Value)) {
        bool bDown = Value > -20000.f;
        SendKey(IK_Joy15, bDown, ProcessedKeys, Time);
    }
    if (Joystick->GetAltFire(State, &Value)) {
        bool bDown = Value > -20000.f;
        SendKey(IK_Joy16, bDown, ProcessedKeys, Time);
    }
}

// UWindowsViewport::VirtualSlot37 (0x3c5b40): takes the size asked for, or the configured one for -1, and moves the
// window or changes between it and the full screen
UBOOL UWindowsViewport::VirtualSlot37(DWORD NewBlitFlags, INT NewX, INT NewY)
{
    UWindowsClient *Client = GetClient();
    unk_298 = 0;
    if (RenDev && RenDev->unk_48 && !(NewBlitFlags & BLIT_Fullscreen)) {
        if (!(ObjectFlags & RF_Destroyed))
            TryRenderDevice(L"ini:Engine.Engine.WindowedRenderDevice", -1, -1, 0);
        return 0;
    }

    UViewport *SavedViewport = 0;
    if (Client->Engine->Audio && !GIsEditor && !(ObjectFlags & RF_Destroyed))
        SavedViewport = Client->Engine->Audio->GetViewport();

    FRect WindowRect = SavedWindowRect;
    if (Window->hWnd && !(BlitFlags & BLIT_Fullscreen) && !(NewBlitFlags & BLIT_NoWindowChange))
        WindowRect = Window->GetWindowRect();

    INT Width = NewX != -1 ? NewX
        : NewBlitFlags & BLIT_Fullscreen ? Client->FullscreenViewportX
                                         : Client->WindowedViewportX;
    INT Height = NewY != -1 ? NewY
        : NewBlitFlags & BLIT_Fullscreen ? Client->FullscreenViewportY
                                         : Client->WindowedViewportY;
    Width = Align(Width, 2);

    if (BlitFlags & BLIT_Fullscreen) {
        SetFocus(Window->hWnd);
        WindowRect = SavedWindowRect;
        unk_ac = SavedCaps;
        SetTopness();
        VirtualSlot35(0);
        UnregisterHotKey(Window->hWnd, Client->HotKeyAltEsc);
        UnregisterHotKey(Window->hWnd, Client->HotKeyCtrlEsc);
        UnregisterHotKey(Window->hWnd, Client->HotKeyCtrlTab);
    }
    if ((NewBlitFlags & BLIT_Fullscreen) && !(BlitFlags & BLIT_Fullscreen)) {
        SavedWindowRect = WindowRect;
        SavedCaps = unk_ac;
        if (Client->ConfigProperties) {
            Client->ConfigReturnFullscreen = 0;
            DestroyWindow(Client->ConfigProperties->hWnd);
        }
        HoldCount++;
        SendMessageX(Window->hWnd, WM_SETREDRAW, 0, 0);
        SetMenu(Window->hWnd, 0);
        if (!GIsEditor) {
            SetWindowLongX(Window->hWnd, GWL_STYLE,
                           GetWindowLongX(Window->hWnd, GWL_STYLE) & ~(WS_CAPTION | WS_THICKFRAME));
            bBorderRemoved = 1;
        }
        SendMessageX(Window->hWnd, WM_SETREDRAW, 1, 0);
        HoldCount--;
    }

    if (!(NewBlitFlags & BLIT_Temporary))
        ScreenPointer = 0;
    if ((NewBlitFlags & BLIT_Fullscreen) && !GIsEditor && RenDev
        && appStricmp(RenDev->GetClass()->GetName(), L"OpenGLRenderDevice") == 0) {
        unk_298 = 1;
        HoldCount++;
        SendMessageX(Window->hWnd, WM_SETREDRAW, 0, 0);
        Window->MoveWindow(FRect(0, 0, Width, Height), 0);
        SendMessageX(Window->hWnd, WM_SETREDRAW, 1, 0);
        HoldCount--;
    }

    DWORD OldBlitFlags = BlitFlags;
    BlitFlags = NewBlitFlags & ~BLIT_NoWindowChange;
    SizeX = Width;
    SizeY = Height;
    if (GetClient()->Engine && !GetClient()->Engine->IsOnlineGame() && Actor) {
        Actor->fViewportResX = SizeX;
        Actor->fViewportResY = SizeY;
    }
    if (!(NewBlitFlags & BLIT_Fullscreen) && (OldBlitFlags & BLIT_Fullscreen))
        SetMouseCapture(0, 0, 0);
    if (NewBlitFlags & BLIT_Fullscreen) {
        VirtualSlot35(1);
        SetMouseCapture(1, 1, 0);
        RegisterHotKey(Window->hWnd, Client->HotKeyAltEsc, MOD_ALT, VK_ESCAPE);
        RegisterHotKey(Window->hWnd, Client->HotKeyCtrlEsc, MOD_CONTROL, VK_ESCAPE);
        RegisterHotKey(Window->hWnd, Client->HotKeyCtrlTab, MOD_CONTROL, VK_TAB);
    } else if (!(NewBlitFlags & BLIT_Temporary) && !(NewBlitFlags & BLIT_NoWindowChange)) {
        if (bBorderRemoved) {
            HoldCount++;
            SetWindowLongX(Window->hWnd, GWL_STYLE,
                           GetWindowLongX(Window->hWnd, GWL_STYLE) | WS_CAPTION | WS_THICKFRAME);
            HoldCount--;
        }
        FRect Area(0, 0, Width, Height);
        AdjustWindowRect(Area, GetWindowLongX(Window->hWnd, GWL_STYLE), 0);
        if (!(Actor->ShowFlags & SHOW_ChildWindow)) {
            unk_298 = 1;
            HoldCount++;
            Window->MoveWindow(FRect(WindowRect.Min, WindowRect.Min + Area.Size()), 1);
            HoldCount--;
        }
        VirtualSlot35(0);
    }

    if (Client->Engine->Audio && SavedViewport && SavedViewport != Client->Engine->Audio->GetViewport())
        Client->Engine->Audio->SetViewport(SavedViewport);

    UpdateWindowFrame();
    UpdateWindow(Window->hWnd);
    if (!(NewBlitFlags & BLIT_NoWindowChange) && RenDev && !GIsEditor) {
        if (NewBlitFlags & BLIT_Fullscreen) {
            if (Width && Height) {
                Client->FullscreenViewportX = Width;
                Client->FullscreenViewportY = Height;
            }
        } else {
            if (Width && Height) {
                Client->WindowedViewportX = Width;
                Client->WindowedViewportY = Height;
            }
        }
        Client->SaveConfig();
    }

    DWORD CooperativeFlags;
    if (BlitFlags & BLIT_Fullscreen)
        CooperativeFlags = INPUT_EXCLUSIVE | INPUT_FOREGROUND;
    else
        CooperativeFlags = INPUT_NONEXCLUSIVE | INPUT_FOREGROUND;
    if (GMouseDevice) {
        GMouseDevice->Unacquire();
        HRESULT Result = GMouseDevice->SetCooperativeLevel(Window->hWnd, CooperativeFlags);
        if (FAILED(Result))
            DirectInputError(L"Couldn't set cooperative level", Result, 1);
        GMouseDevice->Acquire();
    }
    if (GKeyboardDevice) {
        DWORD KeyboardFlags = INPUT_NONEXCLUSIVE | INPUT_FOREGROUND;
        if (BlitFlags & BLIT_Fullscreen)
            KeyboardFlags |= INPUT_NO_WINDOWS_KEY;
        GKeyboardDevice->Unacquire();
        HRESULT Result = GKeyboardDevice->SetCooperativeLevel(Window->hWnd, KeyboardFlags);
        if (FAILED(Result))
            DirectInputError(L"Couldn't set cooperative level", Result, 1);
        GKeyboardDevice->Acquire();
    }
    VirtualSlot48(1);
    return 1;
}

// UWindowsViewport::UpdateInput (0x3c6330): turns what the devices report into input events
void UWindowsViewport::UpdateInput(UBOOL bReset)
{
    UBOOL bShared = IsInputShared(GetClient()->Engine);
    if (!bReset && bShared) {
        LogNothing(L"[UPDATE INPUT   ]");
        if (GetClient()->Engine->netRole == 1) {
            for (INT i = 0; i < InputSelector->GetPlayerCount(); i++)
                if (InputSelector->GetInputAt(i)->PlayRecordedStart(0))
                    return;
        } else {
            for (INT i = InputSelector->GetPlayerCount() - 1; i >= 0; i--)
                if (InputSelector->GetInputAt(i)->PlayRecordedStart(0))
                    return;
        }
    } else {
        if (Input->PlayRecordedStart(bReset))
            return;
    }

    BYTE ProcessedKeys[256];
    appMemset(ProcessedKeys, 0, sizeof(ProcessedKeys));
    if (bReset) {
        BYTE KeyState[256];
        appMemset(KeyState, 0, sizeof(KeyState));
        KeyState[VK_NUMLOCK] = GetKeyState(VK_NUMLOCK);
        KeyState[VK_CAPITAL] = GetKeyState(VK_CAPITAL);
        KeyState[VK_SCROLL] = GetKeyState(VK_SCROLL);
        SetKeyboardState(KeyState);
    } else if (bShared) {
        Input->bSendsInput = 1;
    }

    UWindowsClient *Client = GetClient();
    if (Client && Client->JoystickMgr && Client->JoystickMgr->UseJoystick && Client->JoystickMgr->HasCurrentJoystick()) {
        check(Client);
        DOUBLE Delta = Clamp(CurrentTime - LastUpdateTime, 0.0, 1.0);
        FJoystick *Joystick = &Client->JoystickMgr->GetCurrent();
        HRESULT Result = Joystick->Device->Poll();
        FInputJoystickState State;
        if (SUCCEEDED(Result) && SUCCEEDED(Joystick->Device->GetDeviceState(sizeof(State), &State))) {
            DOUBLE Time = GetClient()->Engine->GetSeconds();
            FLOAT Strafe = 0.f;
            FLOAT Forward = 0.f;
            FLOAT Turn = 0.f;
            FLOAT Look = 0.f;
            LONG Value = 0;
            if (Joystick->GetStrafe(&State, &Value))
                Strafe = Value * JOYSTICK_AXIS_SCALE;
            if (Joystick->GetForwardBackward(&State, &Value))
                Forward = -Value * JOYSTICK_AXIS_SCALE;
            if (Joystick->GetTurnHead(&State, &Value))
                Turn = Value * JOYSTICK_AXIS_SCALE;
            if (Joystick->GetLookUpDown(&State, &Value))
                Look = Value * JOYSTICK_AXIS_SCALE;
            Input->DirectAxis(IK_JoyX, Strafe, Delta);
            Input->DirectAxis(IK_JoyY, Forward, Delta);
            Input->DirectAxis(IK_JoyZ, Turn, Delta);
            Input->DirectAxis(IK_JoyV, Look, Delta);
            if (Input->UseAnalogAsPad)
                SendStickAsPad(Forward, Strafe, ProcessedKeys, Time);
            else
                SendStickAngle(Forward, Strafe);
            SendJoystickButtons(Joystick, &State, ProcessedKeys, Time);
            ProcessedKeys[IK_JoyX] = 1;
            ProcessedKeys[IK_JoyY] = 1;
            ProcessedKeys[IK_JoyZ] = 1;
            ProcessedKeys[IK_JoyR] = 1;
            ProcessedKeys[IK_JoyU] = 1;
            ProcessedKeys[IK_JoyV] = 1;
        } else if ((Result & INPUT_UNPLUGGED) == INPUT_UNPLUGGED) {
            Client->JoystickMgr->ReleaseDevices();
        } else if (Joystick->bAcquired) {
            Joystick->Device->Acquire();
        } else {
            Input->DirectAxis(IK_JoyX, 0.f, Delta);
            Input->DirectAxis(IK_JoyY, 0.f, Delta);
            Input->DirectAxis(IK_JoyZ, 0.f, Delta);
            Input->DirectAxis(IK_JoyV, 0.f, Delta);
        }
    }

    if (bShared)
        Input->bSendsInput = 0;
    if (!GIsEditor && GMouseDevice)
        ReadMouse();
    if (bUseMouseDevice) {
        ProcessedKeys[IK_LeftMouse] = 1;
        ProcessedKeys[IK_RightMouse] = 1;
        ProcessedKeys[IK_MiddleMouse] = 1;
    }
    SendKeys(bReset, ProcessedKeys);
    if (!bShared && Input->RepeatedKey && CurrentTime >= Input->NextRepeatTime) {
        VirtualSlot30(Input->RepeatedKey, IST_Hold, 1.f);
        Input->NextRepeatTime = CurrentTime + Input->RepeatDelay;
    }
}

// WWindowsViewportWindow::GetWindowClassName (0x3c68a0)
void WWindowsViewportWindow::GetWindowClassName(TCHAR *Result)
{
    MAKE_WINDOW_CLASS_NAME(Result, L"WWindowsViewportWindow");
}

// WWindowsViewportWindow::GetPackageName (0x3c68c0)
const TCHAR *WWindowsViewportWindow::GetPackageName()
{
    return GPackage;
}

// WWindowsViewportWindow::WndProc (0x3c68d0)
LONG WWindowsViewportWindow::WndProc(UINT Message, UINT wParam, LONG lParam)
{
    return Viewport->ViewportWndProc(Message, wParam, lParam);
}

// UWindowsViewport::UWindowsViewport (0x3c6910)
UWindowsViewport::UWindowsViewport(INT PlayerCount)
    : UViewport(PlayerCount)
    , Status(VIEWPORT_Closed)
    , bKeysDisabled(false)
{
    Window = new(L"WWindowsViewportWindow") WWindowsViewportWindow(this);

    HWND Desktop = GetDesktopWindow();
    HDC Context = GetDC(Desktop);
    GetDeviceCaps(Context, BITSPIXEL);
    ColorBytes = 4;
    ReleaseDC(Desktop, Context);

    SavedCursor.x = -1;
    Cursors[0] = LoadCursorX(0, IDC_ARROW);
    Cursors[1] = LoadCursorX(0, IDC_SIZEALL);
    Cursors[2] = LoadCursorX(0, IDC_SIZENESW);
    Cursors[3] = LoadCursorX(0, IDC_SIZENS);
    Cursors[4] = LoadCursorX(0, IDC_SIZENWSE);
    Cursors[5] = LoadCursorX(0, IDC_SIZEWE);
    Cursors[6] = LoadCursorX(0, IDC_WAIT);

    bUseMouseDevice = 0;
    GConfig->GetBool(L"Init", L"UseDIMouse", bUseMouseDevice);
    if (!GIsEditor && !GMouseDevice && bUseMouseDevice) {
        HRESULT Result = GDirectInput->CreateDevice(GUID_SysMouse, &GMouseDevice, 0);
        if (FAILED(Result))
            DirectInputError(L"Couldn't create mouse device", Result, 1);
        Result = GMouseDevice->SetDataFormat(&c_dfDIMouse2);
        if (FAILED(Result))
            DirectInputError(L"Couldn't set mouse data format", Result, 1);

        FInputPropertyNumber Property;
        Property.Header.Size = sizeof(FInputPropertyNumber);
        Property.Header.HeaderSize = sizeof(FInputPropertyHeader);
        Property.Header.Object = 0;
        Property.Header.How = 0;
        Property.Data = 1024;
        Result = GMouseDevice->SetProperty(INPUT_PROPERTY_BUFFERSIZE, &Property.Header);
        if (FAILED(Result))
            DirectInputError(L"Couldn't set mouse buffer size", Result, 1);
        Property.Data = 1;
        Result = GMouseDevice->SetProperty(INPUT_PROPERTY_AXISMODE, &Property.Header);
        if (FAILED(Result))
            DirectInputError(L"Couldn't set relative axis mode for mouse", Result, 1);
    }
    if (!GIsEditor && !GKeyboardDevice) {
        HRESULT Result = GDirectInput->CreateDevice(GUID_SysKeyboard, &GKeyboardDevice, 0);
        if (FAILED(Result))
            DirectInputError(L"Couldn't create mouse device", Result, 1);
        Result = GKeyboardDevice->SetDataFormat(&c_dfDIKeyboard);
        if (FAILED(Result))
            DirectInputError(L"Couldn't set mouse data format", Result, 1);
    }

    Captured = 0;
    unk_28c = 0;
    unk_294 = 1;
    unk_288 = 0;
    DisableAccessibilityKeys();
}

// UWindowsViewport::VirtualSlot25 (0x3c6c50)
void UWindowsViewport::VirtualSlot25(INT Option1, INT Option2)
{
}

// UWindowsViewport::VirtualSlot26 (0x3c6c60)
UBOOL UWindowsViewport::VirtualSlot26()
{
    return 1;
}

// UWindowsViewport::VirtualSlot27 (0x3c6c70)
UBOOL UWindowsViewport::VirtualSlot27(INT Option1, INT Option2, INT Option3)
{
    return 0;
}

// UWindowsViewport::VirtualSlot28 (0x3c6c80)
UBOOL UWindowsViewport::VirtualSlot28(INT Option1, INT Option2, INT Option3, INT Option4, INT Option5)
{
    return 0;
}

// UWindowsViewport::VirtualSlot57 (0x3c6c90)
INT UWindowsViewport::VirtualSlot57()
{
    return (INT)ParentWindow;
}

// UWindowsViewport::VirtualSlot70 (0x3c8850): closes the window
void UWindowsViewport::VirtualSlot70()
{
    DestroyWindow(Window->hWnd);
}
