// versus_window_wizard_pages.cpp -- the launcher's wizard page base and its recovery pages
#define WINDOW_WIZARD
#include "versus_window_controls.h"

#define BM_SETCHECK 0x00f1
#define SW_SHOWNORMAL 1
#define GUnicodeOS 1
typedef char ANSICHAR;
typedef struct HINSTANCE__ *HINSTANCE;

extern "C" {
__declspec(dllimport) HINSTANCE __stdcall ShellExecuteW(HWND, const TCHAR *, const TCHAR *,
    const TCHAR *, const TCHAR *, INT);
__declspec(dllimport) HINSTANCE __stdcall ShellExecuteA(HWND, const ANSICHAR *, const ANSICHAR *,
    const ANSICHAR *, const ANSICHAR *, INT);
__declspec(dllimport) INT __stdcall EndDialog(HWND, INT);
void *__cdecl _alloca(unsigned int Size);
}
__declspec(dllimport) LONG __stdcall SendMessageX(HWND, UINT, UINT, LONG);

INT winGetSizeANSI(const TCHAR *Source);
ANSICHAR *winToANSI(ANSICHAR *Dest, const TCHAR *Source, INT Count);
#define TCHAR_TO_ANSI(str) \
    winToANSI((ANSICHAR *)_alloca(winGetSizeANSI(str)), str, winGetSizeANSI(str))
#define TCHAR_CALL_OS(funcW, funcA) (GUnicodeOS ? (funcW) : (funcA))
#define ShellExecuteX(Window, Verb, File, Parameters, Directory, Show) \
    TCHAR_CALL_OS(ShellExecuteW(Window, Verb, File, Parameters, Directory, Show), \
        ShellExecuteA(Window, TCHAR_TO_ANSI(Verb), TCHAR_TO_ANSI(File), \
            TCHAR_TO_ANSI(Parameters), TCHAR_TO_ANSI(Directory), Show))

const TCHAR *appBaseDir();

// WWizardPage::WWizardPage
WWizardPage::WWizardPage(const TCHAR *InText, INT InControlId, WWindow *InOwner)
    : WDialog(InText, InControlId, InOwner), Owner(InOwner)
{
}

inline void Button_SetCheck(WButton &Button, INT Check)
{
    SendMessageX(Button, BM_SETCHECK, Check, 0);
}

// The page that chooses which safe options the game starts with.
class WConfigPageSafeOptions : public WWizardPage
{
public:
    WWindow *Wizard;
    WButton NoSoundButton;
    WButton DefaultResButton;
    WButton ResetConfigButton;
    WButton NoProcessorButton;
    WButton NoJoyButton;
    void OnInitDialog();
};

// The page shown after a failed start.
class WConfigPageSafeMode : public WWizardPage
{
public:
    WWindow *Wizard;
    void OnWebButton();
};

// WConfigPageSafeOptions::OnInitDialog: every option except the configuration reset starts checked.
void WConfigPageSafeOptions::OnInitDialog()
{
    WDialog::OnInitDialog();
    Button_SetCheck(NoSoundButton, 1);
    Button_SetCheck(DefaultResButton, 1);
    Button_SetCheck(ResetConfigButton, 0);
    Button_SetCheck(NoProcessorButton, 1);
    Button_SetCheck(NoJoyButton, 1);
}

// WConfigPageSafeMode::OnWebButton: opens the engine's version page and closes the wizard.
void WConfigPageSafeMode::OnWebButton()
{
    ShellExecuteX(*this, L"open", L"http://unreal.epicgames.com/versions.htm", L"", appBaseDir(),
        SW_SHOWNORMAL);
    EndDialog(*Wizard, 0);
}

// Scaffolding for the link, not part of the unit.
inline void *operator new(unsigned int, void *Mem) { return Mem; }
void Driver_6530(void **Mem, const TCHAR **Text, WWindow *Owner)
{
    new (Mem[0]) WWizardPage(Text[0], 1, Owner);
    new (Mem[1]) WWizardPage(Text[1], 2, Owner);
    new (Mem[2]) WWizardPage(Text[2], 3, Owner);
}
