// Work item 0030: Versus RVA 0x68b0-0x6c86 (launcher/splash window code).
#include "../build.h"
#include "../../unreal_types.h"
#include "../core/app_instance.h"
#include "../core/windows_gdi_types.h"
#include "../window/delegate.h"
#include "../classes/object_globals.h"
#include "../core/windows_bitmap.h"

typedef int BOOL, INT, INT_PTR;
typedef unsigned int UINT, WPARAM;

extern "C" __declspec(dllimport) unsigned int __cdecl wcslen(const TCHAR*);
extern "C" __declspec(dllimport) int __cdecl _wcsicmp(const TCHAR*, const TCHAR*);
extern "C" __declspec(dllimport) TCHAR* __cdecl wcscpy(TCHAR*, const TCHAR*);

typedef struct HWND__ *HWND;
typedef struct HINSTANCE__ *HINSTANCE;
typedef long LONG;
typedef long LPARAM;

extern "C" __declspec(dllimport) HWND __stdcall GetDlgItem(HWND hDlg, INT nIDDlgItem);
extern "C" __declspec(dllimport) INT __stdcall GetSystemMetrics(INT nIndex);
extern "C" __declspec(dllimport) BOOL __stdcall SetWindowPos(HWND hWnd, HWND hWndInsertAfter, INT X, INT Y, INT cx, INT cy, UINT uFlags);
extern "C" __declspec(dllimport) BOOL __stdcall UpdateWindow(HWND hWnd);
extern "C" __declspec(dllimport) BOOL __stdcall SetForegroundWindow(HWND hWnd);

#define SM_CXSCREEN      0
#define SM_CYSCREEN      1
#define HWND_TOPMOST     ((HWND)-1)
#define HWND_NOTOPMOST   ((HWND)-2)
#define SWP_NOSIZE       0x0001
#define SWP_NOMOVE       0x0002
#define SWP_SHOWWINDOW   0x0040
#define STM_SETIMAGE     0x0172
#define IMAGE_BITMAP     0
#define WM_SETICON       0x0080
#define ICON_BIG         1

// Unicode/ANSI OS wrappers imported from the Window/Core layer (Unreal "...X" helpers).
__declspec(dllimport) UINT __stdcall GetWindowsDirectoryX(TCHAR* Buffer, UINT Size);
__declspec(dllimport) UINT __stdcall GetSystemDirectoryX(TCHAR* Buffer, UINT Size);
__declspec(dllimport) DWORD __stdcall GetModuleFileNameX(void* Module, TCHAR* Buffer, DWORD Size);
__declspec(dllimport) HWND __stdcall CreateDialogParamX(HINSTANCE hInstance, const TCHAR* Template, HWND hWndParent, DLGPROC DialogProc, LPARAM InitParam);
__declspec(dllimport) LONG __stdcall SendMessageX(HWND hWnd, UINT Msg, WPARAM wParam, LPARAM lParam);
__declspec(dllimport) HICON __stdcall LoadIconX(HINSTANCE hInstance, const TCHAR* IconName);

INT __stdcall SplashDialogProc(HWND hWnd, UINT Message, WPARAM wParam, LPARAM lParam);

#define MAKEINTRESOURCEW(i) ((const TCHAR*)((DWORD)((unsigned short)(i))))
#define IDDIALOG_Splash 119
#define IDC_Logo        1024
#define IDICON_Setup    128

// RVA 0x68b0: Unreal's InitSplash. Near match (vc71 /O2 /Gy /GX): only the load of
// Filename is scheduled later than retail. The retail build keeps the bitmap's size and
// handle in registers, which the explicit copies below reproduce.
void InitSplash(const TCHAR* Filename)
{
	HBITMAP hBitmap = 0;
	INT SizeX = 0, SizeY = 0;
	FWindowsBitmap Bitmap(1);
	if (Filename)
	{
		Bitmap.LoadFile(Filename);
		SizeX = Bitmap.SizeX;
		SizeY = Bitmap.SizeY;
		hBitmap = Bitmap.GetBitmapHandle();
	}
	hWndSplash = CreateDialogParamX(hInstance, MAKEINTRESOURCEW(IDDIALOG_Splash), 0, SplashDialogProc, 0);
	if (hWndSplash)
	{
		HWND hWndLogo = GetDlgItem(hWndSplash, IDC_Logo);
		if (hWndLogo)
		{
			SetWindowPos(hWndSplash, HWND_TOPMOST, (GetSystemMetrics(SM_CXSCREEN) - SizeX) / 2, (GetSystemMetrics(SM_CYSCREEN) - SizeY) / 2, SizeX, SizeY, SWP_SHOWWINDOW);
			SetWindowPos(hWndSplash, HWND_NOTOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE);
			SendMessageX(hWndLogo, STM_SETIMAGE, IMAGE_BITMAP, (LPARAM)hBitmap);
			UpdateWindow(hWndSplash);
		}
	}
}

inline INT appStrlen(const TCHAR* S) { return wcslen(S); }
inline INT appStricmp(const TCHAR* A, const TCHAR* B) { return _wcsicmp(A, B); }
inline TCHAR* appStrcpy(TCHAR* Dest, const TCHAR* Src) { return wcscpy(Dest, Src); }

// RVA 0x69e0: cache the OS directories and the executable path, mapping .ICD to .EXE.
void InitLauncherPaths()
{
	GetWindowsDirectoryX(GWindowsDir, 256);
	GetSystemDirectoryX(GSystemDir, 256);
	GetModuleFileNameX(0, GModuleFile, 256);
	if (appStricmp(GModuleFile + appStrlen(GModuleFile) - 4, L".ICD") == 0)
		appStrcpy(GModuleFile + appStrlen(GModuleFile) - 4, L".EXE");
}

class FString
{
public:
	TCHAR* Data;
	INT ArrayNum;
	INT ArrayMax;
	const TCHAR* operator*() const
	{
		return ArrayNum ? Data : L"";
	}
};

template <class T> class TArray
{
public:
	T* Data;
	INT ArrayNum;
	INT ArrayMax;
};

#include "../window/dialog.h"

// RVA 0x6a80 (WConfigWizard destructor) and RVA 0x6b20 (constructor) take `this` on the
// stack, end in ret 4 and omit EH state stores: link-time-optimised code, not attempted.

// RVA 0x6bc0
void WConfigWizard::OnInitDialog()
{
	WWizardDialog::OnInitDialog();
	SendMessageX(hWnd, WM_SETICON, ICON_BIG, (WPARAM)LoadIconX(hInstance, MAKEINTRESOURCEW(IDICON_Setup)));
	RefreshPage();
	SendMessageX(hWnd, WM_SETICON, ICON_BIG, (WPARAM)LoadIconX(hInstance, MAKEINTRESOURCEW(IDICON_Setup)));
	LogoBitmap.LoadFile(L"..\\Help\\Logo.bmp");
	SendMessageX(LogoStatic.hWnd, STM_SETIMAGE, IMAGE_BITMAP, (LPARAM)LogoBitmap.GetBitmapHandle());
	SetText(*Title);
	SetForegroundWindow(hWnd);
}
