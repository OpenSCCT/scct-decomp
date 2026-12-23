// manager_destroy.cpp -- what the window manager releases when it goes away
#include "registration.h"
#include "../core/core_globals.h"
#include "window_globals.h"

extern "C" __declspec(dllimport) BOOL __stdcall DeleteObject(HGDIOBJ Object);

// UWindowManager::Destroy
void UWindowManager::Destroy()
{
    UObject::Destroy();
    DeleteObject(BrushBlack);
    DeleteObject(BrushWhite);
    DeleteObject(BrushGrayE0);
    DeleteObject(BrushGrayC8);
    DeleteObject(BrushGrayA0);
    DeleteObject(BrushGray40);
    DeleteObject(BrushGray80);
    DeleteObject(BrushButtonFace);
    DeleteObject(BrushGrayA0Alternate);
    DeleteObject(BrushGrayB4);
    DeleteObject(BrushGrayC5);
    DeleteObject(BrushCyanC8);
    DeleteObject(BrushCyan8C);
    GWindowManager = 0;
    if (!GIsCriticalError)
        Tick(0.0f);
    GWindows.Empty();
    GWindowsToDelete.Empty();
    PropertyWindows.Empty();
}
