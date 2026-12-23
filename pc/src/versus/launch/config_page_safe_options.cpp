// Work item 0031 (LTCG retry): Versus RVA 0x6ce0 (destructor), 0x6d90
// (constructor) and 0x6f50 (OK handler) of the launcher options dialog
// (vtable 0x10c0e400) that toggles " -nosound", " -defaultres", the .ini
// reset, " -nommx -nokni -nok6" and " -nojoy", then ShellExecutes the game.
// Its base is the page with the constructor 0x6530 and the destructor 0x64d0.
// All three units were link-time optimised.
// Status (try_ltcg.py, /O2 /Gy /GX, roots Driver_6ce0 Driver_6d90
// Driver_6f50 Driver_6530 Driver_64d0): 0x6d90 and 0x6f50 MATCH. 0x6ce0
// links byte-identical to retail, but the tool flags the devirtualised
// `call [vtable+0x14]` (MaybeDestroy) because it compares our vtable
// slot contents with retail's, so it never prints MATCH.
// 0x6f50 keeps an EBP frame and ends with `lea esp,[ebp-0x3c]` because the
// ShellExecute call is UE2's TCHAR_CALL_OS with a TCHAR_TO_ANSI (alloca)
// branch that folds away in this Unicode-only build.
#include "../build.h"
#include "../../unreal_types.h"
#include "../core/memory_allocator.h"
#include "../core/name.h"
#include "../core/memory_operators.h"
#include "../core/app_instance.h"
#include "../core/file_manager.h"

typedef struct HWND__ *HWND;
typedef unsigned int UINT, WPARAM;
typedef long LONG, LPARAM, LRESULT;
typedef struct HINSTANCE__ *HINSTANCE;
#define BM_GETCHECK 0x00F0
#define BM_SETCHECK 0x00F1
#define BST_CHECKED 1
#define SW_SHOWNORMAL 1
// UE2 Window.h reaches these through pointers chosen at startup (retail
// 0x10c74c4c and 0x10c74bd8); declared here as imports, which compile to
// the same indirect calls.
extern "C" __declspec(dllimport) LRESULT __stdcall SendMessageX(HWND, unsigned int, WPARAM, LPARAM);
extern "C" __declspec(dllimport) HINSTANCE __stdcall ShellExecuteX(HWND, const TCHAR *, const TCHAR *, const TCHAR *, const TCHAR *, INT);
extern "C" __declspec(dllimport) int __stdcall EndDialog(HWND, INT);

inline void *operator new(unsigned int Size, const TCHAR *Tag) { return GMalloc->Malloc(Size, Tag); }
inline void operator delete(void *Ptr, const TCHAR *Tag) { GMalloc->Free(Ptr); }

class FArray
{
public:
    void *Data;
    INT ArrayNum;
    INT ArrayMax;
    FArray() : Data(0), ArrayNum(0), ArrayMax(0) {}
    INT Add(INT Count, INT ElementSize);
};

template <class T> class TArray : public FArray
{
public:
    INT AddItem(const T &Item)
    {
        INT Index = Add(1, sizeof(T));
        ((T *)Data)[Index] = Item;
        return Index;
    }
    INT RemoveItem(const T &Item);
};

class FString : public FArray
{
public:
    FString() {}
    FString(const TCHAR *In);                       // RVA 0x46c0
    ~FString();                                     // RVA 0x48b0
    FString &operator+=(const TCHAR *Str);          // RVA 0x4930
    FString operator+(const TCHAR *Str) const;      // RVA 0x4990
    const TCHAR *operator*() const { return ArrayNum ? (const TCHAR *)Data : L""; }
};

#include "../window/dialog.h"

// The constructor at 0x4cd0 and the button's at 0x4ed0.
WControl::WControl(WWindow *InOwnerWindow, INT InId, WNDPROC InSuperProc)
    : WWindow(FName(NAME_None), InOwnerWindow), WindowDefWndProc(InSuperProc)
{
    ControlId = InId ? InId : InOwnerWindow->NextControlId++;
    OwnerWindow->Controls.AddItem(this);
}

WButton::WButton(WWindow *InOwner, INT InId, FDelegate InClicked, WNDPROC InSuperProc)
    : WControl(InOwner, InId, InSuperProc ? InSuperProc : SuperProc), ClickDelegate(InClicked),
      bDown(0)
{
}

// RVA 0x215970
WControl::~WControl()
{
    if (OwnerWindow)
        OwnerWindow->Controls.RemoveItem(this);
}

// RVA 0x4e70
WButton::~WButton()
{
    MaybeDestroy();
}

// The page at 0x6530 and 0x64d0.
__declspec(noinline) WWizardPage::WWizardPage(const TCHAR *InText, INT InControlId,
    WWindow *InOwner)
    : WDialog(FName(InText, FNAME_Add), InControlId, InOwner), Owner(InOwner)
{
}

WWizardPage::~WWizardPage()
{
    MaybeDestroy();
}

const TCHAR *appPackage();          // RVA 0xe6d0
extern "C" __declspec(dllimport) unsigned long __stdcall GetModuleFileNameX(void *, TCHAR *, unsigned long);  // 0x10c74b98
extern "C" __declspec(dllimport) unsigned int __cdecl wcslen(const TCHAR *);
extern const TCHAR *const PATH_SEPARATOR;                   // retail 0x10c71704
extern TCHAR appBaseDir_Result[256];                        // local static, retail 0x10ccb238

// RVA 0xe5e0: UE2 appBaseDir.
__declspec(noinline) const TCHAR *appBaseDir()
{
    if (!appBaseDir_Result[0])
    {
        GetModuleFileNameX(hInstance, appBaseDir_Result, 256);
        INT i;
        for (i = (INT)wcslen(appBaseDir_Result) - 1; i > 0; i--)
            if (appBaseDir_Result[i - 1] == PATH_SEPARATOR[0] || appBaseDir_Result[i - 1] == '/')
                break;
        appBaseDir_Result[i] = 0;
    }
    return appBaseDir_Result;
}

// Whether a button of the page is checked.
inline UBOOL IsChecked(WButton &Button)
{
    return SendMessageX(Button, BM_GETCHECK, 0, 0) == BST_CHECKED;
}

// RVA 0x6d90
WConfigPageSafeOptions::WConfigPageSafeOptions(WWizardDialog *InWizard)
    : WWizardPage(L"ConfigPageSafeOptions", 0x7e5, InWizard), Wizard(InWizard),
      NoSoundButton(this, 0x454, FDelegate()), DefaultResButton(this, 0x457, FDelegate()),
      ResetConfigButton(this, 0x459, FDelegate()), NoProcessorButton(this, 0x45a, FDelegate()),
      NoJoyButton(this, 0x45b, FDelegate())
{
}

// RVA 0x6ce0
WConfigPageSafeOptions::~WConfigPageSafeOptions()
{
    MaybeDestroy();
}

extern "C" void *__cdecl _alloca(unsigned int);
#pragma intrinsic(_alloca)
const INT GUnicodeOS = 1;   // Unicode-only build: the ANSI branches fold away
INT winGetSizeANSI(const TCHAR *Str);
ANSICHAR *winToANSI(ANSICHAR *ACh, const TCHAR *InUCh, INT Count);
#define TCHAR_TO_ANSI(str) winToANSI((ANSICHAR *)_alloca(winGetSizeANSI(str)), str, winGetSizeANSI(str))
#define TCHAR_CALL_OS(funcW, funcA) (GUnicodeOS ? (funcW) : (funcA))
extern "C" __declspec(dllimport) HINSTANCE __stdcall ShellExecuteA(HWND, const ANSICHAR *, const ANSICHAR *, const ANSICHAR *, const ANSICHAR *, INT);
// RVA 0x6f50
WWizardPage *WConfigPageSafeOptions::GetNext()
{
    FString Params;
    if (IsChecked(NoSoundButton))
        Params += L" -nosound";
    if (IsChecked(DefaultResButton))
        Params += L" -defaultres";
    if (IsChecked(ResetConfigButton))
        GFileManager->Delete(*(FString(appPackage()) + L".ini"), 0, 0);
    if (IsChecked(NoProcessorButton))
        Params += L" -nommx -nokni -nok6";
    if (IsChecked(NoJoyButton))
        Params += L" -nojoy";
    TCHAR_CALL_OS(ShellExecuteX(0, L"open", L"", *Params, appBaseDir(), SW_SHOWNORMAL),
                  ShellExecuteA(0, "open", TCHAR_TO_ANSI(L""), TCHAR_TO_ANSI(*Params),
                      TCHAR_TO_ANSI(appBaseDir()), SW_SHOWNORMAL));
    WWindow *Dialog = Wizard;
    EndDialog(Dialog->hWnd, 0);
    return 0;
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
inline void *operator new(unsigned int, void *Memory) { return Memory; }
void Driver_6ce0(WConfigPageSafeOptions *Object)
{
    Object->WConfigPageSafeOptions::~WConfigPageSafeOptions();
}
WConfigPageSafeOptions *Driver_6d90(void *Memory, WWizardDialog *Owner)
{
    Escape(&WButton::SuperProc);
    Escape(&GMalloc);
    return new (Memory) WConfigPageSafeOptions(Owner);
}
INT Driver_6f50(WConfigPageSafeOptions *Object)
{
    Escape(&GFileManager);
    return (INT)Object->WConfigPageSafeOptions::GetNext();
}
// Stand-ins for the many retail dialogs built on the 0x6530 base.
void Driver_6530(void **Memory, const TCHAR *Name, WWindow *Owner)
{
    new (Memory[0]) WWizardPage(Name, 1, Owner);
    new (Memory[1]) WWizardPage(Name, 2, Owner);
    new (Memory[2]) WWizardPage(Name, 3, Owner);
    new (Memory[3]) WWizardPage(Name, 4, Owner);
    new (Memory[4]) WWizardPage(Name, 5, Owner);
    new (Memory[5]) WWizardPage(Name, 6, Owner);
}
// Stand-ins for the other retail dialogs destroyed through the 0x64d0 base.
class Driver_DialogA : public WWizardPage
{
public:
    Driver_DialogA(WWindow *InOwner) : WWizardPage(L"ConfigPageSafeOptions",
        0x7e4, InOwner) {}
    ~Driver_DialogA() { MaybeDestroy(); }
};
class Driver_DialogB : public WWizardPage
{
public:
    Driver_DialogB(WWindow *InOwner) : WWizardPage(L"ConfigPageSafeOptions",
        0x7e3, InOwner) {}
    ~Driver_DialogB() { MaybeDestroy(); }
};
void Driver_64d0(void **Memory, WWindow *Owner)
{
    new (Memory[0]) Driver_DialogA(Owner);
    new (Memory[1]) Driver_DialogB(Owner);
    ((Driver_DialogA *)Memory[2])->Driver_DialogA::~Driver_DialogA();
    ((Driver_DialogB *)Memory[3])->Driver_DialogB::~Driver_DialogB();
}
