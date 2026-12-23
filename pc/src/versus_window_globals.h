// versus_window_globals.h -- the windows of the program and their fonts and brushes
#ifndef VERSUS_WINDOW_GLOBALS_H
#define VERSUS_WINDOW_GLOBALS_H

#include "unreal_types.h"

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
class WManagedWindow;
class WPropertiesBase;
class WProperties;

extern unsigned long CustomColors[16];
extern ANSICHAR NotifyIconTipAnsi[64];
extern TArray<WManagedWindow *> GManagedWindows;
extern TArray<WPropertiesBase *> DeletedPropertyWindows;
extern TArray<WProperties *> PropertyWindows;

#endif
