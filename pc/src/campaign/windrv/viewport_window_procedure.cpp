// viewport_window_procedure.cpp -- UWindowsViewport: what its window does with a message of Windows
#include "driver_client.h"
#include "windrv_globals.h"
#include "../core/app_exit.h"
#include "../core/app_text.h"
#include "../core/platform_windows.h"
#include "../engine/game_flow.h"
#include "../object/object_enums.h"
#include "../render/canvas_batches.h"
#include "../render/render_device.h"
#include "../render/scene_node.h"
#include "../window/property_window.h"
#include "../window/window_resources.h"

void ShareShaderModel3(UBOOL bNew, UBOOL bSend);            // 0x5dda0, the name is invented

// The two halves of a message's second parameter as the place of the mouse
struct POINTS {
    short x;
    short y;
};
#define MAKEPOINTS(Value) (*(POINTS *)&(Value))

#define MOUSE_KEYS 0x73     // the buttons of the mouse among the bits of a mouse message

// Whether the mouse has moved since its button went down, and when that was. The names are
// invented. Each one has a section of its own, because the byte gate takes private data only at the
// start of one.
#pragma bss_seg(".bss$01")
static LONG GClickTimeMiddle;       // 0x11230518
#pragma bss_seg(".bss$02")
static LONG GClickTimeRight;        // 0x1123051c
#pragma bss_seg(".bss$03")
static LONG GClickTimeLeft;         // 0x11230520
#pragma bss_seg(".bss$04")
static UBOOL GDraggedMiddle;        // 0x11230524
#pragma bss_seg(".bss$05")
static UBOOL GDraggedRight;         // 0x11230528
#pragma bss_seg(".bss$06")
static UBOOL GDraggedLeft;          // 0x1123052c
#pragma bss_seg()

// The buttons among the bits of a mouse message, as the editor counts them, with the shift keys. It
// repeats what GetMouseButtons does. The move of the mouse has this code inline at two places. The
// name is invented.
static __forceinline DWORD GetEditorButtons(const UWindowsViewport *Viewport, DWORD Used)
{
    DWORD Buttons = 0;
    if (Used & 0x01)
        Buttons = 0x0001;
    if (Used & 0x02)
        Buttons |= 0x0002;
    if (Used & 0x10)
        Buttons |= 0x0004;
    if (Used & 0x20)
        Buttons |= 0x2000;
    if (Used & 0x40)
        Buttons |= 0x4000;
    if (Viewport->Input->KeyState[IK_Shift] & KEYSTATE_Down)
        Buttons |= 0x0100;
    if (Viewport->Input->KeyState[IK_Ctrl] & KEYSTATE_Down)
        Buttons |= 0x0080;
    if (Viewport->Input->KeyState[IK_Alt] & KEYSTATE_Down)
        Buttons |= 0x0200;
    return Buttons;
}

// FAKEMATCH: the original most likely takes Abs of both distances. With Abs for both the sum ends
// in the register of the second one. This twin of Abs has two exits and turns the order around. The
// name is invented.
inline INT AbsWithTwoExits(INT A)
{
    if (A >= 0)
        return A;
    return -A;
}

// UWindowsViewport::GetMouseButtons: the buttons and shift keys of a mouse message as the editor
// counts them. windows_viewport.cpp holds the record of its bytes. It stands here as well because
// the compiler uses what it knows about it in the function below. The name is invented.
DWORD UWindowsViewport::GetMouseButtons(BYTE Keys) const
{
    INT Used = Keys & MOUSE_KEYS;
    DWORD Buttons = 0;
    if (Used & 0x01)
        Buttons = 0x0001;
    if (Used & 0x02)
        Buttons |= 0x0002;
    if (Used & 0x10)
        Buttons |= 0x0004;
    if (Used & 0x20)
        Buttons |= 0x2000;
    if (Used & 0x40)
        Buttons |= 0x4000;
    if (Input->KeyState[IK_Shift] & KEYSTATE_Down)
        Buttons |= 0x0100;
    if (Input->KeyState[IK_Ctrl] & KEYSTATE_Down)
        Buttons |= 0x0080;
    if (Input->KeyState[IK_Alt] & KEYSTATE_Down)
        Buttons |= 0x0200;
    return Buttons;
}

// UWindowsViewport::ViewportWndProc: answers one message of the viewport's window. It opens and
// closes the window, passes keys and mouse moves on to the engine and gives the devices back while
// another program is in front.
LONG UWindowsViewport::ViewportWndProc(UINT Message, UINT wParam, LONG lParam)
{
    UWindowsClient *Client = GetClient();
    if (HoldCount || Client->Viewports.FindItemIndex(this) == -1 || !Actor)
        return DefWindowProcX(Window->hWnd, Message, wParam, lParam);

    if (Message == MessageMouseWheel) {
        Message = WM_MOUSEWHEEL;
        wParam = MAKELONG(0, wParam);
    }

    switch (Message) {
    case WM_CREATE:
        Status = VIEWPORT_Open;
        Client->MakeCurrent(this);
        ImmAssociateContext(Window->hWnd, 0);
        if (!GIsEditor)
            SetFocus(Window->hWnd);
        return 0;

    case WM_DESTROY: {
        if (RenDev)
            RenDev->Exit();
        DWORD OwnerWindow = 0;
        Parse(appCmdLine(), L"HWND=", OwnerWindow);
        if (OwnerWindow) {
            SetParent(Window->hWnd, 0);
            SetFocus((HWND)OwnerWindow);
        }
        VirtualSlot35(0);
        if (Status == VIEWPORT_Open)
            Status = VIEWPORT_Closing;
        if (!GIsEditor)
            appRequestExit(0);
        return 0;
    }

    case WM_PAINT:
        if (BlitFlags & 0x111) {
            unk_88 = 1;
            ValidateRect(Window->hWnd, 0);
            return 0;
        }
        return 1;

    case WM_SETCURSOR:
        if (LOWORD(lParam) == 1 || GIsSlowTask) {
            if (GIsEditor)
                SetModeCursor();
            return 0;
        }
        return DefWindowProcX(Window->hWnd, Message, wParam, lParam);

    case WM_MOUSEACTIVATE:
        return 1;

    case WM_ACTIVATEAPP:
        if (!wParam) {
            if (IsFullscreen()) {
                GetClient()->Engine->VirtualSlot53(1);
                VirtualSlot48(0);
            }
            RestoreAccessibilityKeys();
            if (!GIsEditor) {
                while (ShowCursor(1) < 0)
                    ;
            }
        } else {
            if (IsFullscreen()) {
                GetClient()->Engine->VirtualSlot53(0);
                VirtualSlot48(1);
            }
            DisableAccessibilityKeys();
            if (!GIsEditor) {
                UBOOL bShaderModel3 = GetClient()->ShaderModel == 3;
                if (bShaderModel3 && GEngine->bMultiplayer)
                    ShareShaderModel3(bShaderModel3, 1);
            }
        }
        return 0;

    case WM_CANCELMODE:
        VirtualSlot35(0);
        break;

    case WM_KEYDOWN:
    case WM_SYSKEYDOWN:
        if (!GIsEditor && !Captured)
            SetMouseCapture(1, 1, 0);
        if (wParam == IK_F4 && (GetKeyState(IK_Alt) & 0x8000)) {
            if (GGameFlow->State == 1) {
                if (Actor)
                    Actor->VirtualSlot184(40, 0, 0);
                else
                    appRequestExit(0);
            }
        } else if (wParam == IK_Enter && (GetKeyState(IK_Alt) & 0x8000)) {
            VirtualSlot48(0);
            if (!IsFullscreen())
                RenDev->SetRes(this, Client->FullscreenViewportX,
                    Client->FullscreenViewportY, 1, 0);
            VirtualSlot52(0);
            VirtualSlot48(1);
        } else if (VirtualSlot30(wParam, IST_Press, 1.f)) {
            if (!IsRealtime())
                Repaint(1);
        }
        if (ParentWindow && GIsEditor) {
            if (wParam == IK_F1)
                PostMessageX(ParentWindow, Message, IK_F2, lParam);
            else if (wParam != IK_Tab && wParam != IK_Enter && wParam != IK_Alt)
                PostMessageX(ParentWindow, Message, wParam, lParam);
        }
        if (GIsEditor)
            SetModeCursor();
        return 0;

    case WM_KEYUP:
    case WM_SYSKEYUP:
        if (VirtualSlot30(wParam, IST_Release, 1.f)) {
            if (!IsRealtime())
                Repaint(1);
        }
        if (ParentWindow && GIsEditor) {
            if (wParam == IK_F1)
                PostMessageX(ParentWindow, Message, IK_F2, lParam);
            else if (wParam != IK_Tab && wParam != IK_Enter && wParam != IK_Alt)
                PostMessageX(ParentWindow, Message, wParam, lParam);
        }
        if (GIsEditor)
            SetModeCursor();
        return 0;

    case WM_LBUTTONDBLCLK:
        if (GIsEditor || !bUseMouseDevice) {
            if (SizeX && SizeY && !(BlitFlags & BLIT_Fullscreen))
                Client->Engine->MouseDown(this, 0x400, LOWORD(lParam), HIWORD(lParam));
        }
        return 0;

    case WM_ACTIVATE:
        if (!wParam) {
            if (GMouseDevice)
                GMouseDevice->Unacquire();
            if (GKeyboardDevice)
                GKeyboardDevice->Unacquire();
            GetClient()->JoystickMgr->Unacquire();
            VirtualSlot35(0);
        } else {
            if (!GIsEditor) {
                if (IsIconic(Window->hWnd)) {
                    while (ShowCursor(1) < 0)
                        ;
                } else {
                    while (ShowCursor(0) >= 0)
                        ;
                }
            }
            if (GMouseDevice)
                GMouseDevice->Acquire();
            if (GKeyboardDevice)
                GKeyboardDevice->Acquire();
            GetClient()->JoystickMgr->Acquire();
        }
        return 0;

    case WM_SIZE: {
        INT NewX = LOWORD(lParam);
        INT NewY = HIWORD(lParam);
        if (!RenDev)
            return 0;
        if (unk_298) {
            unk_298 = 0;
            return 0;
        }
        if (wParam == SIZE_MINIMIZED) {
            VirtualSlot48(0);
            VirtualSlot52(1);
        } else if (wParam == SIZE_MAXIMIZED) {
            VirtualSlot48(0);
            if (IsFullscreen()) {
                NewX = Client->FullscreenViewportX;
                NewY = Client->FullscreenViewportY;
            } else {
                NewX = Client->WindowedViewportX;
                NewY = Client->WindowedViewportY;
            }
            RenDev->SetRes(this, NewX, NewY, IsFullscreen(), 0);
            VirtualSlot48(1);
            VirtualSlot52(0);
        } else if (wParam == SIZE_RESTORED) {
            VirtualSlot48(0);
            RenDev->SetRes(this, NewX, NewY, IsFullscreen(), 0);
            VirtualSlot48(1);
            VirtualSlot52(0);
        }
        if (GIsEditor)
            Repaint(0);
        return 0;
    }

    case WM_KILLFOCUS: {
        DWORD ProcessId;
        GetWindowThreadProcessId(wParam ? (HWND)wParam : GetForegroundWindow(), &ProcessId);
        if (ProcessId != GetCurrentProcessId())
            RenDev->RestoreGamma();
        SetMouseCapture(0, 0, 0);
        VirtualSlot35(0);
        if (!GIsEditor)
            Input->ResetInput(0);
        if (BlitFlags & BLIT_Fullscreen) {
            HoldCount++;
            ShowWindow(Window->hWnd, SW_SHOWMINNOACTIVE);
            HoldCount--;
            unk_20c = 1;
        }
        if (GMouseDevice)
            GMouseDevice->Unacquire();
        if (GKeyboardDevice)
            GKeyboardDevice->Unacquire();
        GetClient()->JoystickMgr->Unacquire();
        GetClient()->MakeCurrent(0);
        return 0;
    }

    case WM_SETFOCUS:
        if (Input)
            Input->ResetInput(0);
        if (GMouseDevice)
            GMouseDevice->Acquire();
        if (GKeyboardDevice)
            GKeyboardDevice->Acquire();
        GetClient()->JoystickMgr->Acquire();
        GetClient()->MakeCurrent(this);
        SetModeCursor();
        ImmAssociateContext(Window->hWnd, 0);
        if (RenDev)
            RenDev->SetGamma(this, 0, 0);
        return 0;

    case WM_ERASEBKGND:
    case WM_DISPLAYCHANGE:
        return 0;

    case WM_ENTERSIZEMOVE:
        VirtualSlot48(0);
        return 0;

    case WM_EXITSIZEMOVE:
        VirtualSlot48(1);
        return 0;

    case WM_HOTKEY:
        return 0;

    case WM_LBUTTONDOWN:
    case WM_RBUTTONDOWN:
    case WM_MBUTTONDOWN:
    case WM_XBUTTONDOWN: {
        if (!GIsEditor && !Client->bInMenuLoop && !Captured)
            SetMouseCapture(1, 1, 0);
        if ((!GIsEditor && bUseMouseDevice) || Client->bInMenuLoop)
            return DefWindowProcX(Window->hWnd, Message, wParam, lParam);
        if (GIsEditor) {
            FCameraSceneNode SceneNode(this, Actor, Actor->Location, Actor->Rotation,
                Actor->FovAngle);
            FCanvasUtil CanvasUtil(this, 0);
            FVector Dir = SceneNode.Deproject(CanvasUtil.CanvasToClip.TransformFPlane(
                FPlane(LOWORD(lParam), HIWORD(lParam), 0, 1)));
            Client->Engine->VirtualSlot45(Dir);
        }
        HWND EditorWindow = GetParent(GetParent(GetParent(ParentWindow)));
        SendMessageX(EditorWindow, WM_COMMAND, 0x8010, 0);
        Client->Engine->MouseDown(this, GetMouseButtons(wParam), LOWORD(lParam), HIWORD(lParam));
        if (Message == WM_LBUTTONDOWN) {
            GDraggedLeft = 0;
            GClickTimeLeft = GetMessageTime();
            VirtualSlot30(IK_LeftMouse, IST_Press, 1.f);
        } else if (Message == WM_RBUTTONDOWN) {
            GDraggedRight = 0;
            GClickTimeRight = GetMessageTime();
            VirtualSlot30(IK_RightMouse, IST_Press, 1.f);
        } else if (Message == WM_MBUTTONDOWN) {
            GDraggedMiddle = 0;
            GClickTimeMiddle = GetMessageTime();
            VirtualSlot30(IK_MiddleMouse, IST_Press, 1.f);
        } else if (Message == WM_XBUTTONDOWN) {
            if (wParam & 0x20)
                VirtualSlot30(IK_XButton4, IST_Press, 1.f);
            else if (wParam & 0x40)
                VirtualSlot30(IK_XButton5, IST_Press, 1.f);
        }
        VirtualSlot35(1);
        return 0;
    }

    case WM_LBUTTONUP:
    case WM_RBUTTONUP:
    case WM_MBUTTONUP:
    case WM_XBUTTONUP: {
        if ((!GIsEditor && bUseMouseDevice) || Client->bInMenuLoop)
            return DefWindowProcX(Window->hWnd, Message, wParam, lParam);
        POINT Point;
        Point.x = 0;
        Point.y = 0;
        ClientToScreen(Window->hWnd, &Point);
        INT X = SavedCursor.x != -1 ? SavedCursor.x - Point.x : LOWORD(lParam);
        INT Y = SavedCursor.x != -1 ? SavedCursor.y - Point.y : HIWORD(lParam);
        INT Key;
        DWORD Button;
        if (Message == WM_LBUTTONUP) {
            GetMessageTime();
            Key = IK_LeftMouse;
            Button = 1;
        } else if (Message == WM_MBUTTONUP) {
            GetMessageTime();
            Key = IK_MiddleMouse;
            Button = 4;
        } else if (Message == WM_XBUTTONUP) {
            if (wParam & 0x20) {
                Key = IK_XButton4;
                Button = 0x2000;
            } else if (wParam & 0x40) {
                Key = IK_XButton5;
                Button = 0x4000;
            } else {
                Key = IK_RightMouse;
                Button = 2;
            }
        } else {
            GetMessageTime();
            Key = IK_RightMouse;
            Button = 2;
        }
        VirtualSlot30(Key, IST_Release, 1.f);
        if (!(Input->KeyState[IK_LeftMouse] & KEYSTATE_Down)
            && !(Input->KeyState[IK_MiddleMouse] & KEYSTATE_Down)
            && !(Input->KeyState[IK_RightMouse] & KEYSTATE_Down)
            && !(Input->KeyState[IK_XButton4] & KEYSTATE_Down)
            && !(Input->KeyState[IK_XButton5] & KEYSTATE_Down) && !(BlitFlags & BLIT_Fullscreen))
            VirtualSlot35(0);
        if (!(BlitFlags & BLIT_Fullscreen) && SizeX && SizeY && !GDraggedLeft && !GDraggedRight
            && !GDraggedMiddle) {
            Client->Engine->MouseUp(this, Button, X, Y);
            if (!IsRealtime())
                Repaint(1);
        }
        if (Message == WM_LBUTTONUP)
            GDraggedLeft = 0;
        else if (Message == WM_RBUTTONUP)
            GDraggedRight = 0;
        else if (Message == WM_MBUTTONUP)
            GDraggedMiddle = 0;
        return 0;
    }

    case WM_ENTERMENULOOP:
        Client->bInMenuLoop = 1;
        VirtualSlot35(0);
        UpdateWindowFrame();
        if (GMouseDevice)
            GMouseDevice->Unacquire();
        if (GKeyboardDevice)
            GKeyboardDevice->Unacquire();
        GetClient()->JoystickMgr->Unacquire();
        return 0;

    case WM_EXITMENULOOP:
        Client->bInMenuLoop = 0;
        if (GMouseDevice)
            GMouseDevice->Acquire();
        if (GKeyboardDevice)
            GKeyboardDevice->Acquire();
        GetClient()->JoystickMgr->Acquire();
        return 0;

    case WM_MOUSEWHEEL: {
        short Delta = HIWORD(wParam);
        if ((GIsEditor || !bUseMouseDevice) && Delta) {
            VirtualSlot30(IK_MouseW, IST_Axis, Delta);
            if (Delta < 0) {
                VirtualSlot30(IK_MouseWheelDown, IST_Press, 1.f);
                VirtualSlot30(IK_MouseWheelDown, IST_Release, 1.f);
            } else if (Delta > 0) {
                VirtualSlot30(IK_MouseWheelUp, IST_Press, 1.f);
                VirtualSlot30(IK_MouseWheelUp, IST_Release, 1.f);
            }
            if (GIsEditor)
                Client->Engine->MouseWheel(this, GetMouseButtons(wParam), Delta);
        }
        return 0;
    }

    case WM_CHAR:
    case WM_SYSCHAR:
        if (wParam != IK_Enter && Client->Engine->Key(this, wParam)) {
            if (!IsRealtime())
                Repaint(1);
            if (GIsEditor)
                SetModeCursor();
        } else if (Message == WM_SYSCHAR) {
            return DefWindowProcX(Window->hWnd, Message, wParam, lParam);
        }
        return 0;

    case WM_MOUSEMOVE: {
        if (!GIsEditor && bUseMouseDevice) {
            POINT Point;
            GetCursorPos(&Point);
            ScreenToClient((HWND)GetWindow(), &Point);
            Client->Viewports(0)->WindowsMouseX = Point.x;
            Client->Viewports(0)->WindowsMouseY = Point.y;
            if (bShowWindowsMouse && SelectedCursor <= 6)
                SetCursor(Cursors[SelectedCursor]);
        } else {
            if (Client->bInMenuLoop)
                return 0;
            POINT Center;
            RECT Rect;
            GetClientRect(Window->hWnd, &Rect);
            DWORD Buttons = (BYTE)wParam & MOUSE_KEYS;
            if (GIsEditor) {
                POINT Point;
                GetCursorPos(&Point);
                unk_108 = FVector(Point.x, Point.y, 0);
                ScreenToClient((HWND)GetWindow(), &Point);
                unk_114 = FVector(Point.x, Point.y, 0);
            }
            if ((!(BlitFlags & BLIT_Fullscreen) && SavedCursor.x == -1)
                || GetClient()->Engine->KeepsCursorFree(this) == 1) {
                DWORD ViewportButtons = GetEditorButtons(this, Buttons);
                Client->Engine->MousePosition(this, (_WORD)Buttons,
                    MAKEPOINTS(lParam).x - Rect.left, MAKEPOINTS(lParam).y - Rect.top);
                if (GetClient()->Engine->KeepsCursorFree(this) == 1)
                    Client->Engine->MouseDelta(this, ViewportButtons, 0, 0);
                if (bShowWindowsMouse && SelectedCursor <= 6)
                    SetCursor(Cursors[SelectedCursor]);
            } else {
                Center.x = (Rect.left + Rect.right) / 2;
                Center.y = (Rect.top + Rect.bottom) / 2;
                INT LastX = Center.x;
                INT LastY = Center.y;
                UBOOL bMoved = 0;
                INT Distance = 0;
                INT DeltaX = 0;
                INT DeltaY = 0;
                MSG Msg;
                for (;;) {
                    DWORD Buttons = (BYTE)wParam & MOUSE_KEYS;
                    POINTS Point = MAKEPOINTS(lParam);
                    INT DX = Point.x - LastX;
                    INT DY = Point.y - LastY;
                    Distance += AbsWithTwoExits(DX) + Abs(DY);
                    DeltaX += DX;
                    DeltaY += DY;
                    DWORD ViewportButtons = GetEditorButtons(this, Buttons);
                    if (DX || DY) {
                        bMoved = 1;
                        Client->Engine->MouseDelta(this, ViewportButtons, DX, DY);
                    }
                    if (!PeekMessageX(&Msg, Window->hWnd, WM_MOUSEMOVE, WM_MOUSEMOVE, PM_REMOVE))
                        break;
                    lParam = Msg.lParam;
                    wParam = Msg.wParam;
                    LastX = Point.x;
                    LastY = Point.y;
                }
                if (Distance > 4) {
                    if (wParam & 1)
                        GDraggedLeft = 1;
                    if (wParam & 2)
                        GDraggedRight = 1;
                    if (wParam & 0x10)
                        GDraggedMiddle = 1;
                }
                if (DeltaX)
                    VirtualSlot30(IK_MouseX, IST_Axis, DeltaX);
                if (DeltaY)
                    VirtualSlot30(IK_MouseY, IST_Axis, DeltaY);
                if (DeltaX || DeltaY) {
                    if (!GetClient()->Engine->KeepsCursorFree(this)) {
                        ClientToScreen(Window->hWnd, &Center);
                        SetCursorPos(Center.x, Center.y);
                    }
                }
                if (bMoved && !IsRealtime()) {
                    if (Input->KeyState[IK_Space] & KEYSTATE_Down) {
                        for (INT i = 0; i < Client->Viewports.Num(); i++)
                            Client->Viewports(i)->Repaint(1);
                    } else {
                        Repaint(1);
                    }
                }
                while (PeekMessageX(&Msg, 0, WM_KEYFIRST, WM_KEYLAST, PM_REMOVE)) {
                    TranslateMessage(&Msg);
                    DispatchMessageX(&Msg);
                }
                return 0;
            }
        }
        break;
    }

    case WM_SYSCOMMAND:
        switch (wParam & 0xfff0) {
        case SC_CLOSE:
            if (!IsFullscreen())
                Actor->VirtualSlot184(40, 0, 0);
            else
                Actor->VirtualSlot184(40, 1, 0);
            return 0;
        case SC_SIZE:
        case SC_MOVE:
        case SC_MAXIMIZE:
        case SC_KEYMENU:
            if (IsFullscreen())
                return 0;
            return DefWindowProcX(Window->hWnd, Message, wParam, lParam);
        case SC_SCREENSAVE:
        case SC_MONITORPOWER:
            return 0;
        case SC_NEXTWINDOW:
        case SC_PREVWINDOW:
        case SC_TASKLIST:
        case SC_HOTKEY:
            if (IsFullscreen())
                return 0;
            break;
        default:
            return DefWindowProcX(Window->hWnd, Message, wParam, lParam);
        }
        // The switch between windows goes on into the next case. Retail does the same.

    case WM_POWER:
        if (wParam) {
            if (wParam == 1)
                return -1;
            return DefWindowProcX(Window->hWnd, Message, wParam, lParam);
        }
        return 0;

    default:
        return DefWindowProcX(Window->hWnd, Message, wParam, lParam);
    }
    return 0;
}
