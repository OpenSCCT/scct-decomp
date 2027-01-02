// window_manager.cpp -- UWindowManager
#include "window_manager.h"
#include "window_resources.h"
#include "terminal.h"
#include "../core/program_state.h"

extern "C" __declspec(dllimport) void __stdcall InitCommonControls();

// Registers a window class that takes over a class of the system.
#define REGISTER_CONTROL(Class, SystemClass) \
    MAKE_WINDOW_CLASS_NAME(Name, L#Class); \
    Class::SuperProc = WControl::RegisterWindowClass(Name, SystemClass)

// Registers a window class of the program.
#define REGISTER_WINDOW(Class, Style) \
    MAKE_WINDOW_CLASS_NAME(Name, L#Class); \
    WWindow::RegisterWindowClass(Name, Style)

// UWindowManager::UWindowManager: registers the window classes and makes the brushes and fonts.
UWindowManager::UWindowManager()
{
    InitCommonControls();
    HMODULE Shell = GetModuleHandleW(L"SHELL32.DLL");
    *(FARPROC *)&ShellNotifyIcon = GetProcAddress(Shell, "Shell_NotifyIconW");
    *(FARPROC *)&ShellGetSpecialFolderPath = GetProcAddress(Shell, "SHGetSpecialFolderPathW");
    hInstanceWindow = hInstance;
    WINDOW_CALL(LoadLibraryW(L"RICHED32.DLL"), LoadLibraryA(TCHAR_TO_ANSI(L"RICHED32.DLL")));

    TCHAR Name[256];
    REGISTER_CONTROL(WListBox, L"LISTBOX");
    REGISTER_CONTROL(WItemBox, L"LISTBOX");
    REGISTER_CONTROL(WCheckListBox, L"LISTBOX");
    REGISTER_CONTROL(WBitmapButton, L"BUTTON");
    REGISTER_CONTROL(WColorButton, L"BUTTON");
    REGISTER_CONTROL(WTabControl, L"SysTabControl32");
    REGISTER_CONTROL(WLabel, L"STATIC");
    REGISTER_CONTROL(WGroupBox, L"BUTTON");
    REGISTER_CONTROL(WCustomLabel, L"STATIC");
    REGISTER_CONTROL(WListView, L"SysListView32");
    REGISTER_CONTROL(WEdit, L"EDIT");
    REGISTER_CONTROL(WRichEdit, L"RICHEDIT");
    REGISTER_CONTROL(WComboBox, L"COMBOBOX");
    REGISTER_CONTROL(WEditTerminal, L"EDIT");
    REGISTER_CONTROL(WButton, L"BUTTON");
    REGISTER_CONTROL(WPropertySheet, L"STATIC");
    REGISTER_CONTROL(WToolTip, L"tooltips_class32");
    REGISTER_CONTROL(WCoolButton, L"BUTTON");
    REGISTER_CONTROL(WUrlButton, L"BUTTON");
    REGISTER_CONTROL(WCheckBox, L"BUTTON");
    REGISTER_CONTROL(WScrollBar, L"SCROLLBAR");
    REGISTER_CONTROL(WTreeView, L"SysTreeView32");
    REGISTER_CONTROL(WTrackBar, L"msctls_trackbar32");
    REGISTER_CONTROL(WProgressBar, L"msctls_progress32");
    REGISTER_WINDOW(WTerminal, CS_DBLCLKS);
    REGISTER_WINDOW(WLog, CS_DBLCLKS);
    REGISTER_WINDOW(WPasswordDialog, CS_DBLCLKS);
    REGISTER_WINDOW(WCrashBoxDialog, CS_DBLCLKS);
    REGISTER_WINDOW(WTextScrollerDialog, CS_DBLCLKS);
    REGISTER_WINDOW(WProperties, CS_DBLCLKS);
    REGISTER_WINDOW(WObjectProperties, CS_DBLCLKS);
    REGISTER_WINDOW(WConfigProperties, CS_DBLCLKS);
    REGISTER_WINDOW(WClassProperties, CS_DBLCLKS);
    REGISTER_WINDOW(WWizardDialog, 0);
    REGISTER_WINDOW(WWizardPage, 0);
    REGISTER_WINDOW(WDragInterceptor, CS_DBLCLKS);
    REGISTER_WINDOW(WPictureButton, CS_DBLCLKS);
    REGISTER_WINDOW(WThinScrollBar, CS_DBLCLKS);
    REGISTER_WINDOW(WPropertyPage, CS_DBLCLKS);
    REGISTER_WINDOW(WSplitter, CS_DBLCLKS);
    REGISTER_WINDOW(WSplitterPane, CS_DBLCLKS);
    REGISTER_WINDOW(WSplitterContainer, CS_DBLCLKS);

    BrushBlack = CreateSolidBrush(0x000000);
    BrushWhite = CreateSolidBrush(0xffffff);
    BrushGrayE0 = CreateSolidBrush(0xe0e0e0);
    BrushGrayC8 = CreateSolidBrush(0xc8c8c8);
    BrushGrayA0 = CreateSolidBrush(0xa0a0a0);
    BrushGray40 = CreateSolidBrush(0x404040);
    BrushGray80 = CreateSolidBrush(0x808080);
    BrushGrayA0Alternate = CreateSolidBrush(0xa0a0a0);
    BrushGrayB4 = CreateSolidBrush(0xb4b4b4);
    BrushGrayC5 = CreateSolidBrush(0xc5c5c5);
    BrushButtonFace = CreateSolidBrush(GetSysColor(COLOR_BTNFACE));
    BrushCyanC8 = CreateSolidBrush(0xc8c800);
    BrushCyan8C = CreateSolidBrush(0x8c8c00);

    WORD Pattern[8];
    for (INT i = 0; i < 8; i++)
        Pattern[i] = (WORD)(0x5555 << (i & 1));
    HBITMAP Bitmap = CreateBitmap(8, 8, 1, 1, Pattern);
    BrushDithered = CreatePatternBrush(Bitmap);
    DeleteObject(Bitmap);

    HDC DC = GetDC(0);
    FontText = (HFONT)GetStockObject(DEFAULT_GUI_FONT);
    FontAddress = (HFONT)GetStockObject(DEFAULT_GUI_FONT);
    FontHeadline = (HFONT)GetStockObject(DEFAULT_GUI_FONT);
    ReleaseDC(0, DC);

    MessageOpen = WINDOW_CALL(RegisterWindowMessageW(L"UnrealOpen"),
        RegisterWindowMessageA(TCHAR_TO_ANSI(L"UnrealOpen")));
    MessageMouseWheel = WINDOW_CALL(RegisterWindowMessageW(L"MSWHEEL_ROLLMSG"),
        RegisterWindowMessageA(TCHAR_TO_ANSI(L"MSWHEEL_ROLLMSG")));
}

// UWindowManager::Serialize: names every window to the archive.
void UWindowManager::Serialize(FArchive &Ar)
{
    UObject::Serialize(Ar);
    INT i;
    for (i = 0; i < GWindows.Num(); i++)
        GWindows(i)->Serialize(Ar);
    for (i = 0; i < GClosedWindows.Num(); i++)
        GClosedWindows(i)->Serialize(Ar);
}

// UWindowManager::Tick: deletes the closed windows. Each takes itself off the list.
void UWindowManager::Tick(FLOAT DeltaTime)
{
    while (GClosedWindows.Num())
        delete GClosedWindows(0);
}

// InitWindowing: makes the window manager.
void InitWindowing()
{
    GWindowManager = new(UObject::GetTransientPackage()) UWindowManager;
    GWindowManager->AddToRoot();
}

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
    DeleteObject(BrushGrayA0Alternate);
    DeleteObject(BrushGrayB4);
    DeleteObject(BrushGrayC5);
    DeleteObject(BrushButtonFace);
    DeleteObject(BrushCyanC8);
    DeleteObject(BrushCyan8C);
    GWindowManager = 0;
    if (!GIsCriticalError)
        Tick(0.0f);
    GWindows.Empty();
    GClosedWindows.Empty();
    GPropertiesWindows.Empty();
}
