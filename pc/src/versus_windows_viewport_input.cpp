// versus_windows_viewport_input.cpp -- reads the joystick, the mouse and the keyboard
#include "versus_windows_viewport.h"

struct HIMC__;
typedef HIMC__ *HIMC;
extern "C" {
HIMC __stdcall ImmGetContext(HWND Window);
HIMC __stdcall ImmCreateContext();
HIMC __stdcall ImmAssociateContext(HWND Window, HIMC Context);
BOOL __stdcall ImmReleaseContext(HWND Window, HIMC Context);
__declspec(dllimport) short __stdcall GetKeyState(INT Key);
__declspec(dllimport) BOOL __stdcall SetKeyboardState(BYTE *State);
void *__cdecl memset(void *Dest, INT Value, unsigned int Count);
}
#pragma intrinsic(memset)

#define FAILED(Result) ((LONG)(Result) < 0)
#define LOWORD(Value) ((_WORD)(Value))

enum { VK_SHIFT = 0x10, VK_CONTROL = 0x11, VK_MENU = 0x12, VK_CAPITAL = 0x14, VK_NUMLOCK = 0x90,
    VK_SCROLL = 0x91 };
enum { DIMOFS_X = 0, DIMOFS_Y = 4, DIMOFS_Z = 8, DIMOFS_BUTTON0 = 12, DIMOFS_BUTTON1,
    DIMOFS_BUTTON2, DIMOFS_BUTTON3, DIMOFS_BUTTON4 };

// What happened to a key, and the keys the viewport tells apart.
enum { IST_Press = 1, IST_Hold = 2, IST_Release = 3, IST_Axis = 4 };
enum {
    IK_LeftMouse = 0x01,
    IK_RightMouse = 0x02,
    IK_MiddleMouse = 0x04,
    IK_ExtraMouse1 = 0x05,
    IK_ExtraMouse2 = 0x06,
    IK_Joy1 = 0xc8,
    IK_JoyPovUp = 0xd4,
    IK_JoyPovRight = 0xd5,
    IK_JoyPovDown = 0xd6,
    IK_JoyPovLeft = 0xd7,
    IK_MouseX = 0xe4,
    IK_MouseY = 0xe5,
    IK_MouseW = 0xe7,
    IK_JoyU = 0xe8,
    IK_JoyV = 0xe9,
    IK_JoySlider1 = 0xea,
    IK_JoySlider2 = 0xeb,
    IK_MouseWheelUp = 0xec,
    IK_MouseWheelDown = 0xed,
    IK_JoyX = 0xf0,
    IK_JoyY = 0xf1,
    IK_JoyZ = 0xf2,
    IK_JoyR = 0xf3
};
enum { NUM_JoystickButtons = 16 };

// UWindowsViewport::UpdateInput: turns what the devices report into input events. A reset throws
// away the mouse movement so far and brings the state of the shift and lock keys up to date.
void UWindowsViewport::UpdateInput(UBOOL bReset, FLOAT DeltaSeconds)
{
    if (bInputContext) {
        HIMC Context = ImmGetContext(Window->hWnd);
        if (!Context) {
            Context = ImmCreateContext();
            if (Context)
                ImmAssociateContext(Window->hWnd, Context);
            else
                bInputContext = 0;
        } else {
            ImmReleaseContext(Window->hWnd, Context);
        }
    }

    BYTE ProcessedKeys[256];
    memset(ProcessedKeys, 0, sizeof(ProcessedKeys));
    if (bReset) {
        BYTE KeyState[256];
        memset(KeyState, 0, sizeof(KeyState));
        KeyState[VK_NUMLOCK] = GetKeyState(VK_NUMLOCK);
        KeyState[VK_CAPITAL] = GetKeyState(VK_CAPITAL);
        KeyState[VK_SCROLL] = GetKeyState(VK_SCROLL);
        KeyState[VK_CONTROL] = GetKeyState(VK_CONTROL);
        KeyState[VK_SHIFT] = GetKeyState(VK_SHIFT);
        KeyState[VK_MENU] = GetKeyState(VK_MENU);
        SetKeyboardState(KeyState);
    }

    if (Joystick && GetOuterUWindowsClient()->UseJoystick) {
        FJoystickState State;
        if (FAILED(Joystick->Poll())
            || FAILED(Joystick->GetDeviceState(sizeof(State), &State))) {
            Joystick->Acquire();
        } else {
            for (INT i = 0; i < NUM_JoystickButtons; i++) {
                INT Key = IK_Joy1 + i;
                ProcessedKeys[IK_Joy1 + i] = 1;
                if (!JoystickKeys[Key] && (State.Buttons[i] & 0x80)) {
                    GetOuterUClient()->Engine->InputEvent(this, Key, IST_Press, 0.f);
                    JoystickKeys[Key] = 1;
                } else if (JoystickKeys[Key] == 1 && (State.Buttons[i] & 0x80)) {
                    GetOuterUClient()->Engine->InputEvent(this, Key, IST_Hold, 0.f);
                    JoystickKeys[Key] = 1;
                } else if (JoystickKeys[Key] == 1 && !(State.Buttons[i] & 0x80)) {
                    CauseInputEvent(Key, IST_Release, 0.f);
                    JoystickKeys[Key] = 0;
                }
            }

            INT NewPovKey;
            if (LOWORD(State.Pov[0]) == 0xffff)
                NewPovKey = 0;
            else if (State.Pov[0] < 4500)
                NewPovKey = IK_JoyPovUp;
            else if (State.Pov[0] < 13500)
                NewPovKey = IK_JoyPovRight;
            else if (State.Pov[0] < 22500)
                NewPovKey = IK_JoyPovDown;
            else if (State.Pov[0] < 31500)
                NewPovKey = IK_JoyPovLeft;
            else
                NewPovKey = IK_JoyPovUp;
            if (PovKey != NewPovKey) {
                if (PovKey)
                    GetOuterUClient()->Engine->InputEvent(this, PovKey, IST_Release, 0.f);
                if (NewPovKey)
                    GetOuterUClient()->Engine->InputEvent(this, NewPovKey, IST_Press, 0.f);
                PovKey = NewPovKey;
            }
            ProcessedKeys[IK_JoyPovUp] = 1;
            ProcessedKeys[IK_JoyPovRight] = 1;
            ProcessedKeys[IK_JoyPovDown] = 1;
            ProcessedKeys[IK_JoyPovLeft] = 1;

            Input->DirectAxis(IK_JoyX, (State.X - 32768.f) * (1.f / 65535.f), DeltaSeconds);
            Input->DirectAxis(IK_JoyY, (State.Y - 32768.f) * (1.f / 65535.f), DeltaSeconds);
            Input->DirectAxis(IK_JoyZ, (State.Z - 32768.f) * (1.f / 65535.f), DeltaSeconds);
            Input->DirectAxis(IK_JoyR, (State.RX - 32768.f) * (1.f / 65535.f), DeltaSeconds);
            Input->DirectAxis(IK_JoyU, (State.RY - 32768.f) * (1.f / 65535.f), DeltaSeconds);
            Input->DirectAxis(IK_JoyV, (State.RZ - 32768.f) * (1.f / 65535.f), DeltaSeconds);
            Input->DirectAxis(IK_JoySlider1, (State.Slider[0] - 32768.f) * (1.f / 65535.f),
                DeltaSeconds);
            Input->DirectAxis(IK_JoySlider2, (State.Slider[1] - 32768.f) * (1.f / 65535.f),
                DeltaSeconds);
            ProcessedKeys[IK_JoyX] = 1;
            ProcessedKeys[IK_JoyY] = 1;
            ProcessedKeys[IK_JoyZ] = 1;
            ProcessedKeys[IK_JoyR] = 1;
            ProcessedKeys[IK_JoyU] = 1;
            ProcessedKeys[IK_JoyV] = 1;
            ProcessedKeys[IK_JoySlider1] = 1;
            ProcessedKeys[IK_JoySlider2] = 1;
        }
    }

    DWORD Elements = 1;
    if (bReset) {
        DWORD AllElements = (DWORD)-1;
        if (Mouse)
            Mouse->GetDeviceData(sizeof(FDeviceObjectData), 0, &AllElements, 0);
    }
    while (Elements && Mouse) {
        FDeviceObjectData Data;
        if (FAILED(Mouse->GetDeviceData(sizeof(FDeviceObjectData), &Data, &Elements, 0))) {
            Mouse->Acquire();
            Elements = 0;
        } else if (Elements) {
            switch (Data.Offset) {
            case DIMOFS_X:
                GetOuterUClient()->Engine->InputEvent(this, IK_MouseX, IST_Axis, (INT)Data.Data);
                break;
            case DIMOFS_Y:
                GetOuterUClient()->Engine->InputEvent(this, IK_MouseY, IST_Axis, -(INT)Data.Data);
                break;
            case DIMOFS_Z:
                GetOuterUClient()->Engine->InputEvent(this, IK_MouseW, IST_Axis, (INT)Data.Data);
                if ((INT)Data.Data < 0) {
                    GetOuterUClient()->Engine->InputEvent(this, IK_MouseWheelDown, IST_Press, 0.f);
                    GetOuterUClient()->Engine->InputEvent(this, IK_MouseWheelDown, IST_Release,
                        0.f);
                } else if ((INT)Data.Data > 0) {
                    GetOuterUClient()->Engine->InputEvent(this, IK_MouseWheelUp, IST_Press, 0.f);
                    GetOuterUClient()->Engine->InputEvent(this, IK_MouseWheelUp, IST_Release, 0.f);
                }
                break;
            case DIMOFS_BUTTON0:
                if (Data.Data & 0x80)
                    GetOuterUClient()->Engine->InputEvent(this, IK_LeftMouse, IST_Press, 0.f);
                else
                    GetOuterUClient()->Engine->InputEvent(this, IK_LeftMouse, IST_Release, 0.f);
                break;
            case DIMOFS_BUTTON1:
                if (Data.Data & 0x80)
                    GetOuterUClient()->Engine->InputEvent(this, IK_RightMouse, IST_Press, 0.f);
                else
                    GetOuterUClient()->Engine->InputEvent(this, IK_RightMouse, IST_Release, 0.f);
                break;
            case DIMOFS_BUTTON2:
                if (Data.Data & 0x80)
                    GetOuterUClient()->Engine->InputEvent(this, IK_MiddleMouse, IST_Press, 0.f);
                else
                    GetOuterUClient()->Engine->InputEvent(this, IK_MiddleMouse, IST_Release, 0.f);
                break;
            case DIMOFS_BUTTON3:
                if (Data.Data & 0x80)
                    GetOuterUClient()->Engine->InputEvent(this, IK_ExtraMouse1, IST_Press, 0.f);
                else
                    GetOuterUClient()->Engine->InputEvent(this, IK_ExtraMouse1, IST_Release, 0.f);
                break;
            case DIMOFS_BUTTON4:
                if (Data.Data & 0x80)
                    GetOuterUClient()->Engine->InputEvent(this, IK_ExtraMouse2, IST_Press, 0.f);
                else
                    GetOuterUClient()->Engine->InputEvent(this, IK_ExtraMouse2, IST_Release, 0.f);
                break;
            }
        }
    }
    ProcessedKeys[IK_LeftMouse] = 1;
    ProcessedKeys[IK_RightMouse] = 1;
    ProcessedKeys[IK_MiddleMouse] = 1;
    ProcessedKeys[IK_ExtraMouse1] = 1;

    UBOOL bFocused = bReset && GetFocus() == Window->hWnd;
    for (INT i = 0; i < 256; i++) {
        if (!ProcessedKeys[i]) {
            if (!Input->KeyDown(i)) {
                if (bFocused && (GetKeyState(i) & 0x8000))
                    GetOuterUClient()->Engine->InputEvent(this, i, IST_Press, 0.f);
            } else if (!(GetKeyState(i) & 0x8000)) {
                GetOuterUClient()->Engine->InputEvent(this, i, IST_Release, 0.f);
            }
        }
    }
}
