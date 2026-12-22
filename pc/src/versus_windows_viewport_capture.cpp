// versus_windows_viewport_capture.cpp -- when a viewport owns the mouse
#include "versus_windows_viewport.h"

extern "C" __declspec(dllimport) HWND __stdcall SetActiveWindow(HWND Window);

// UWindowsViewport::SetMouseCapture: hides the cursor and keeps it, or gives it back.
void UWindowsViewport::SetMouseCapture(UBOOL bCapture, UBOOL bClip, UBOOL bFocusOnly)
{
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
            if (!GetOuterUClient()->Engine->KeepsCursorFree(this))
                SetCursorPos((Area.left + Area.right) / 2, (Area.top + Area.bottom) / 2);
            SetCapture(Window->hWnd);
            while (ShowCursor(0) >= 0)
                ;
        }
    } else {
        if (!(BlitFlags & 1))
            SetCapture(0);
        if (SavedCursor.x != -1) {
            if (!GetOuterUClient()->Engine->KeepsCursorFree(this))
                SetCursorPos(SavedCursor.x, SavedCursor.y);
            SavedCursor.x = -1;
            while (ShowCursor(1) < 0)
                ;
        }
    }
    ClipCursor(bClip ? &Area : 0);
    Captured = bCapture;
}
