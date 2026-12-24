// window_resources.h -- what the window manager prepares for all windows: window classes, brushes, fonts, messages
#ifndef CAMPAIGN_WINDOW_WINDOW_RESOURCES_H
#define CAMPAIGN_WINDOW_WINDOW_RESOURCES_H

#include "window.h"

// The name with which a window class is registered: that of the program stands in front.
#define MAKE_WINDOW_CLASS_NAME(Result, Class) appSprintf(Result, L"%sUnreal%s", appPackage(), Class)

// What every window class defines in its .cpp file.
#define WINDOW_FUNCTIONS(Class) \
    Class::~Class() { MaybeDestroy(); } \
    const TCHAR *Class::GetPackageName() { return GPackage; } \
    void Class::GetWindowClassName(TCHAR *Result) { MAKE_WINDOW_CLASS_NAME(Result, L#Class); }

const TCHAR *appPackage();                  // 0x3d2220

extern TCHAR GPackage[];                    // 0x111f2d00
extern TArray<WWindow *> GWindows;          // 0x11317090: every window
extern TArray<WWindow *> GClosedWindows;    // 0x11317078: windows to delete, name invented
extern TArray<WProperties *> GPropertiesWindows;    // 0x11317084: every window with properties, name invented

// The brushes, named after their colours. The names are invented.
extern HBRUSH BrushBlack;                   // 0x11316df4
extern HBRUSH BrushWhite;                   // 0x11317008
extern HBRUSH BrushGrayE0;                  // 0x11316e00
extern HBRUSH BrushGrayC8;                  // 0x11317010
extern HBRUSH BrushGrayA0;                  // 0x11317020
extern HBRUSH BrushGray40;                  // 0x1131700c
extern HBRUSH BrushGray80;                  // 0x11316ff8
extern HBRUSH BrushGrayA0Alternate;         // 0x11317024
extern HBRUSH BrushGrayB4;                  // 0x11316ffc
extern HBRUSH BrushGrayC5;                  // 0x11316ff0
extern HBRUSH BrushButtonFace;              // 0x11316a24
extern HBRUSH BrushCyanC8;                  // 0x11317018
extern HBRUSH BrushCyan8C;                  // 0x11317028
extern HBRUSH BrushDithered;                // 0x1131704c

// The font of dialogs, three times. The names are invented.
extern HFONT FontText;                      // 0x11317050
extern HFONT FontAddress;                   // 0x11317058
extern HFONT FontHeadline;                  // 0x11316de0

// Messages registered under a name. The names of the variables are invented.
extern UINT MessageOpen;                    // 0x11316a2c: UnrealOpen
extern UINT MessageMouseWheel;              // 0x11316dec: MSWHEEL_ROLLMSG

// Functions of SHELL32.DLL that are looked up when the program starts.
struct _NOTIFYICONDATAW;
extern BOOL (__stdcall *ShellNotifyIcon)(DWORD Message, _NOTIFYICONDATAW *Data);                    // 0x11317070
extern BOOL (__stdcall *ShellGetSpecialFolderPath)(HWND Owner, TCHAR *Path, int Folder, BOOL bCreate);  // 0x11317040

#endif // CAMPAIGN_WINDOW_WINDOW_RESOURCES_H
