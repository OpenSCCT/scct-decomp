// target_platform_dialog.cpp -- the dialog that asks for the platform whose data the program builds
#include "../window/window_api.h"
#include "containers.h"
#include "target_platform.h"

#define WM_INITDIALOG 0x0110
#define SM_CXSCREEN 0
#define SM_CYSCREEN 1

// The buttons of the dialog. The names are invented after the platforms they choose.
#define BUTTON_XBOX 1013
#define BUTTON_PLAYSTATION2 3
#define BUTTON_WINDOWS 1014
#define BUTTON_GAMECUBE 4

// CenterWindow: moves a window to the middle of the screen. Nothing reads the second parameter. The name is invented.
void CenterWindow(HWND Window, INT)
{
    RECT Rect;
    GetWindowRect(Window, &Rect);
    INT ScreenX = GetSystemMetrics(SM_CXSCREEN);
    INT ScreenY = GetSystemMetrics(SM_CYSCREEN);
    Rect.left = (ScreenX - (Rect.right - Rect.left)) / 2;
    Rect.top = (ScreenY - (Rect.bottom - Rect.top)) / 2;
    SetWindowPos(Window, HWND_NOTOPMOST, Rect.left, Rect.top, 0, 0, SWP_NOSIZE);
}

// TargetPlatformDialogProc: serves the dialog; each button sets the platform and ends it. The name is invented.
int __stdcall TargetPlatformDialogProc(HWND Window, UINT Message, WPARAM wParam, LPARAM lParam)
{
    switch (Message) {
    case WM_INITDIALOG:
        CenterWindow(Window, 1);
        return 1;
    case WM_COMMAND:
        if (LOWORD(wParam) == BUTTON_XBOX) {
            EndDialog(Window, LOWORD(wParam));
            GTargetPlatform = TP_Xbox;
            return 1;
        } else if (LOWORD(wParam) == BUTTON_PLAYSTATION2) {
            EndDialog(Window, LOWORD(wParam));
            GTargetPlatform = TP_PlayStation2;
            return 1;
        } else if (LOWORD(wParam) == BUTTON_WINDOWS) {
            EndDialog(Window, LOWORD(wParam));
            GTargetPlatform = TP_Windows;
            return 1;
        } else if (LOWORD(wParam) == BUTTON_GAMECUBE) {
            EndDialog(Window, LOWORD(wParam));
            GTargetPlatform = TP_GameCube;
            return 1;
        } else {
            EndDialog(Window, LOWORD(wParam));
            GTargetPlatform = TP_Windows;
            return 1;
        }
    }
    return 0;
}
