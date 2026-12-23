// notify_icon.h -- the icon of the log window in the notification area
#ifndef VERSUS_WINDOW_NOTIFY_ICON_H
#define VERSUS_WINDOW_NOTIFY_ICON_H

#include "../../unreal_types.h"
#include "../core/windows_gdi_types.h"

struct NOTIFYICONDATAW {
    DWORD cbSize;
    struct HWND__ *hWnd;
    unsigned int uID;
    unsigned int uFlags;
    unsigned int uCallbackMessage;
    HICON hIcon;
    TCHAR szTip[128];
    DWORD dwState;
    DWORD dwStateMask;
    TCHAR szInfo[256];
    unsigned int uTimeout;
    TCHAR szInfoTitle[64];
    DWORD dwInfoFlags;
};

// The Unicode layer's pointer to Shell_NotifyIconW.
typedef INT (__stdcall *ShellNotifyIconProc)(DWORD Message, NOTIFYICONDATAW *Data);
extern ShellNotifyIconProc ShellNotifyIconW;
extern NOTIFYICONDATAW NotifyIcon;

#endif
