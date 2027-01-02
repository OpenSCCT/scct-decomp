// splash_screen.cpp -- shows the picture of the launcher from a thread of its own while the game loads
#include "../window/windows_bitmap.h"
#include "../core/containers.h"

#define STM_SETIMAGE 0x0172
#define IMAGE_BITMAP 0
#define SM_CXSCREEN 0
#define SM_CYSCREEN 1
#define DIALOG_SPLASH 119                       // resources of the module, names invented
#define LABEL_PICTURE 1024

extern "C" {
__declspec(dllimport) BOOL __stdcall GetMessageA(MSG *, HWND, UINT, UINT);
__declspec(dllimport) BOOL __stdcall GetMessageW(MSG *, HWND, UINT, UINT);
__declspec(dllimport) LRESULT __stdcall DispatchMessageA(const MSG *);
__declspec(dllimport) LRESULT __stdcall DispatchMessageW(const MSG *);
}

int __stdcall SplashDialogProc(HWND Window, UINT Message, WPARAM wParam, LPARAM lParam);

// The picture, its size, its window and its thread. The names are invented.
extern HWND GSplashWindow;                      // 0x111f2d08
extern HBITMAP GSplashBitmap;                   // 0x111f2d0c
extern INT GSplashSizeX;                        // 0x111f2d10
extern INT GSplashSizeY;                        // 0x111f2d14
extern DWORD GUnk_111f2d18;                     // 0x111f2d18, the number of the thread
extern HANDLE GSplashThread;                    // 0x111f2d1c

// SplashThread: opens the window in the middle of the screen and serves it until it is told to quit. The name is
// invented; InitSplash starts the thread with it.
DWORD __stdcall SplashThread(LPVOID)
{
    GSplashWindow = WINDOW_CALL(
        CreateDialogParamW(hInstance, MAKEINTRESOURCE(DIALOG_SPLASH), 0, SplashDialogProc, 0),
        CreateDialogParamA(hInstance, (LPCSTR)MAKEINTRESOURCE(DIALOG_SPLASH), 0, SplashDialogProc, 0));
    if (GSplashWindow) {
        HWND Picture = GetDlgItem(GSplashWindow, LABEL_PICTURE);
        if (Picture) {
            SetWindowPos(GSplashWindow, HWND_TOPMOST, (GetSystemMetrics(SM_CXSCREEN) - GSplashSizeX) / 2,
                (GetSystemMetrics(SM_CYSCREEN) - GSplashSizeY) / 2, GSplashSizeX, GSplashSizeY, SWP_SHOWWINDOW);
            SetWindowPos(GSplashWindow, HWND_NOTOPMOST, 0, 0, 0, 0, SWP_NOSIZE | SWP_NOMOVE);
            SendMessageX(Picture, STM_SETIMAGE, IMAGE_BITMAP, (LPARAM)GSplashBitmap);
            UpdateWindow(GSplashWindow);
            MSG Message;
            while (WINDOW_CALL(GetMessageW(&Message, 0, 0, 0), GetMessageA(&Message, 0, 0, 0)))
                WINDOW_CALL(DispatchMessageW(&Message), DispatchMessageA(&Message));
        }
    }
    return 0;
}

// InitSplash: loads the picture and starts the thread that shows it. The name is that of the same function in Versus.
void InitSplash(const TCHAR *Filename)
{
    FWindowsBitmap Bitmap(1);
    if (Filename && Bitmap.LoadFile(Filename)) {
        GSplashBitmap = Bitmap.GetBitmapHandle();
        GSplashSizeX = Bitmap.SizeX;
        GSplashSizeY = Bitmap.SizeY;
    }
    GSplashThread = CreateThread(0, 0, SplashThread, 0, 0, &GUnk_111f2d18);
}
