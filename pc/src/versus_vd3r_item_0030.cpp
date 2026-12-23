// Work item 0030 (LTCG retry): Versus RVA 0x68b0, 0x6a80, 0x6b20.
//
// 0x6a80 / 0x6b20 are the destructor and constructor of the setup-wizard dialog
// whose vtable is at 0x10c0ea18. It derives from the dialog of item 0029
// (WWizardDialog, ctor 0x66b0 / dtor 0x65e0).
// 0x68b0 is Unreal's InitSplash. All three were checked with try_ltcg.py, /O2 /Gy /GX.
// The wrappers GetWindowsDirectoryX etc. must be extern "C": under /GX the compiler
// then treats InitLauncherPaths as non-throwing and drops the last EH state store
// in the constructor, as retail does.
#include "versus_build.h"
#include "unreal_types.h"
#include "versus_core_names.h"
#include "versus_app_instance.h"
#include "versus_windows_gdi_types.h"
#include "versus_window_delegate.h"
#include "versus_object_globals.h"
#include "versus_windows_bitmap.h"

typedef int BOOL, INT, INT_PTR;
typedef struct HWND__ *HWND;
typedef unsigned int UINT, WPARAM;
typedef long LONG, LPARAM, LRESULT;

inline void *operator new(unsigned int, void *Mem) { return Mem; }

class FArray
{
public:
    void *Data;
    INT ArrayNum;
    INT ArrayMax;
    FArray() : Data(0), ArrayNum(0), ArrayMax(0) {}
    ~FArray();
    void Remove(INT Index, INT Count, INT ElementSize);
    INT Add(INT Count, INT ElementSize);
};

template <class T> class TArray : public FArray
{
public:
    TArray() {}
    __declspec(noinline) ~TArray() { Remove(0, ArrayNum, sizeof(T)); }
    T &operator()(INT i) { return ((T *)Data)[i]; }
    INT AddItem(const T &Item)
    {
        INT Index = Add(1, sizeof(T));
        (*this)(Index) = Item;
        return Index;
    }
};

class FString
{
public:
    TCHAR *Data;
    INT ArrayNum;
    INT ArrayMax;
    FString() : Data(0), ArrayNum(0), ArrayMax(0) {}
    ~FString();                                                  // RVA 0x48b0
};

#include "versus_window_dialogs.h"

inline WCoolButton::WCoolButton(WWindow *InOwner, INT InId, FDelegate InClicked,
    DWORD InFrameFlags)
    : WButton(InOwner, InId, InClicked), unk_94(0), FrameFlags(InFrameFlags)
{
}

__declspec(noinline) WWizardDialog::WWizardDialog()
    : WDialog(FName(NAME_WizardDialog), 0x68),
      BackButton(this, 3, FDelegate(this, (TDelegate)&WWizardDialog::OnBack)),
      NextButton(this, 1004, FDelegate(this, (TDelegate)&WWizardDialog::OnNext)),
      FinishButton(this, 1005, FDelegate(this, (TDelegate)&WWizardDialog::VirtualSlot64)),
      CancelButton(this, 2, FDelegate(this, (TDelegate)&WWizardDialog::OnCancel)),
      PageHolder(this, 1061), unk_2f8(0)
{
}

__declspec(noinline) WWizardDialog::~WWizardDialog()
{
    MaybeDestroy();
}

// Out-of-line callees, defined here so the link gives them their LTCG conventions.
__declspec(noinline) inline WControl::WControl(WWindow *InOwnerWindow, INT InId, WNDPROC InSuperProc)
    : WWindow(FName(NAME_None), InOwnerWindow), WindowDefWndProc(InSuperProc)
{
    ControlId = InId ? InId : InOwnerWindow->NextControlId++;
    OwnerWindow->Controls.AddItem(this);
}

inline WButton::WButton(WWindow *InOwner, INT InId, FDelegate InClicked, WNDPROC InSuperProc)
    : WControl(InOwner, InId, InSuperProc ? InSuperProc : SuperProc), ClickDelegate(InClicked),
      bDown(0)
{}

inline WCoolButton::~WCoolButton() { MaybeDestroy(); }
__declspec(noinline) inline WLabel::~WLabel() { MaybeDestroy(); }

typedef struct HINSTANCE__ *HINSTANCE;

extern "C" __declspec(dllimport) unsigned int __cdecl wcslen(const TCHAR *);
extern "C" __declspec(dllimport) int __cdecl _wcsicmp(const TCHAR *, const TCHAR *);
extern "C" __declspec(dllimport) TCHAR *__cdecl wcscpy(TCHAR *, const TCHAR *);
inline INT appStrlen(const TCHAR *S) { return wcslen(S); }
inline INT appStricmp(const TCHAR *A, const TCHAR *B) { return _wcsicmp(A, B); }
inline TCHAR *appStrcpy(TCHAR *Dest, const TCHAR *Src) { return wcscpy(Dest, Src); }

// Unicode/ANSI OS wrappers imported from the Window/Core layer (Unreal "...X" helpers).
extern "C" __declspec(dllimport) UINT __stdcall GetWindowsDirectoryX(TCHAR *Buffer, UINT Size);
extern "C" __declspec(dllimport) UINT __stdcall GetSystemDirectoryX(TCHAR *Buffer, UINT Size);
extern "C" __declspec(dllimport) DWORD __stdcall GetModuleFileNameX(void *Module, TCHAR *Buffer, DWORD Size);

// RVA 0x69e0: cache the OS directories and the executable path, mapping .ICD to .EXE.
void InitLauncherPaths()
{
    GetWindowsDirectoryX(GWindowsDir, 256);
    GetSystemDirectoryX(GSystemDir, 256);
    GetModuleFileNameX(0, GModuleFile, 256);
    if (appStricmp(GModuleFile + appStrlen(GModuleFile) - 4, L".ICD") == 0)
        appStrcpy(GModuleFile + appStrlen(GModuleFile) - 4, L".EXE");
}

#define IDC_Logo 1024

// RVA 0x6b20
WConfigWizard::WConfigWizard()
    : LogoStatic(this, IDC_Logo), unk_34c(0)
{
    InitLauncherPaths();
}

// RVA 0x6a80. Byte-identical after binding, but try_ltcg.py flags the operand of the
// inlined MaybeDestroy's `call [vtable+0x14]` as a constant that differs: it compares
// the vtable contents (stub pointers) with retail, as for item 0029's 0x65e0.
WConfigWizard::~WConfigWizard()
{
    MaybeDestroy();
}

extern "C" __declspec(dllimport) HWND __stdcall GetDlgItem(HWND hDlg, INT nIDDlgItem);
extern "C" __declspec(dllimport) INT __stdcall GetSystemMetrics(INT nIndex);
extern "C" __declspec(dllimport) BOOL __stdcall SetWindowPos(HWND hWnd, HWND hWndInsertAfter, INT X, INT Y, INT cx, INT cy, UINT uFlags);
extern "C" __declspec(dllimport) BOOL __stdcall UpdateWindow(HWND hWnd);
__declspec(dllimport) HWND __stdcall CreateDialogParamX(HINSTANCE hInstance, const TCHAR *Template, HWND hWndParent, DLGPROC DialogProc, LPARAM InitParam);
__declspec(dllimport) LONG __stdcall SendMessageX(HWND hWnd, UINT Msg, WPARAM wParam, LPARAM lParam);

#define SM_CXSCREEN      0
#define SM_CYSCREEN      1
#define HWND_TOPMOST     ((HWND)-1)
#define HWND_NOTOPMOST   ((HWND)-2)
#define SWP_NOSIZE       0x0001
#define SWP_NOMOVE       0x0002
#define SWP_SHOWWINDOW   0x0040
#define STM_SETIMAGE     0x0172
#define IMAGE_BITMAP     0
#define MAKEINTRESOURCEW(i) ((const TCHAR *)((DWORD)((unsigned short)(i))))
#define IDDIALOG_Splash  119

INT __stdcall SplashDialogProc(HWND hWnd, UINT Message, WPARAM wParam, LPARAM lParam);

// RVA 0x68b0: Unreal's InitSplash (link-time generated, ordinary cdecl).
void InitSplash(const TCHAR *Filename)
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

// Scaffolding for the link, not part of the unit.
void Driver_6b20(void *Mem) { new (Mem) WConfigWizard; }
void Driver_6a80(WConfigWizard *D) { D->WConfigWizard::~WConfigWizard(); }
void Driver_68b0(const TCHAR *F) { InitSplash(F); }
