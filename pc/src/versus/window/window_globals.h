// window_globals.h -- the windows of the program and their fonts and brushes
#ifndef VERSUS_WINDOW_WINDOW_GLOBALS_H
#define VERSUS_WINDOW_WINDOW_GLOBALS_H

#include "../../unreal_types.h"

class UWindowManager;
class WLog;

extern WLog *GLogWindow;
extern struct HBRUSH__ *BrushGray80;
extern struct HBRUSH__ *BrushWhite;
extern UBOOL bNotifyIconShown;
extern UWindowManager *GWindowManager;
extern struct HWND__ *hWndSplash;

class FString;
extern FString GLastNewObjectClass;

template<class T> class TArray;
class WWindow;
class WProperties;

extern unsigned long CustomColors[16];
extern ANSICHAR NotifyIconTipAnsi[64];
extern TArray<WWindow *> GWindows;              // every window, 0x10c9776c
extern TArray<WWindow *> GWindowsToDelete;      // 0x10c97778
extern TArray<WProperties *> PropertyWindows;   // 0x10c97784; the name is ours

#endif
