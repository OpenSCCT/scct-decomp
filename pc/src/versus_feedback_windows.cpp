// versus_feedback_windows.cpp -- the progress window of long operations
//
// The class shows a dialog with a progress bar and a line of text. Only the slots recovered here
// are named; the class is not named in the program.
#include "versus_build.h"
#include "unreal_types.h"
#include "versus_core_globals.h"

typedef struct HWND__ *HWND;
struct POINT { INT x, y; };
struct MSG {
    HWND hwnd;
    DWORD message;
    DWORD wParam;
    INT lParam;
    DWORD time;
    POINT pt;
};
enum { SW_SHOW = 5, PM_REMOVE = 1, WM_SETTEXT = 0xc, PBM_SETRANGE = 0x401, PBM_SETPOS = 0x402 };
#define MAKELONG(Low, High) ((INT)((_WORD)(Low) | ((DWORD)(_WORD)(High) << 16)))

extern "C" {
__declspec(dllimport) INT __stdcall ShowWindow(HWND Window, INT Command);
__declspec(dllimport) INT __stdcall UpdateWindow(HWND Window);
__declspec(dllimport) INT __stdcall SendMessageW(HWND, DWORD Message, DWORD wParam, INT lParam);
__declspec(dllimport) INT __stdcall SendMessageA(HWND, DWORD Message, DWORD wParam, INT lParam);
__declspec(dllimport) INT __stdcall PeekMessageW(MSG *, HWND, DWORD First, DWORD Last, DWORD);
__declspec(dllimport) INT __stdcall TranslateMessage(const MSG *Message);
__declspec(dllimport) INT __stdcall DispatchMessageW(const MSG *Message);
__declspec(dllimport) INT __cdecl _vsnwprintf(TCHAR *Dest, unsigned int Count,
                                              const TCHAR *Format, char *Arguments);
void *__cdecl _alloca(unsigned int Size);
}

// The program is Unicode only, but the ANSI half of each call is still compiled.
#define GUnicodeOS 1
INT winGetSizeANSI(const TCHAR *Text);
ANSICHAR *winToANSI(ANSICHAR *Dest, const TCHAR *Text, INT Count);
#define TCHAR_TO_ANSI(Text) \
    winToANSI((ANSICHAR *)_alloca(winGetSizeANSI(Text)), Text, winGetSizeANSI(Text))
#define TCHAR_CALL_OS(FuncW, FuncA) (GUnicodeOS ? (FuncW) : (FuncA))

inline INT SendMessageLX(HWND Window, DWORD Message, DWORD wParam, const TCHAR *lParam)
{
    return TCHAR_CALL_OS(SendMessageW(Window, Message, wParam, (INT)lParam),
                         SendMessageA(Window, Message, wParam, (INT)TCHAR_TO_ANSI(lParam)));
}

class FProgressWindow {
public:
    virtual void BeginSlowTask(const TCHAR *Task, UBOOL StatusWindow);
    virtual UBOOL __cdecl StatusUpdatef(INT Numerator, INT Denominator, const TCHAR *Format, ...);

    INT unk_4[2];
    INT SlowTaskCount;
    HWND hWndProgressBar;
    HWND hWndProgressText;
    HWND hWndProgressDlg;
};

// FProgressWindow::BeginSlowTask: shows the window and the name of the task.
void FProgressWindow::BeginSlowTask(const TCHAR *Task, UBOOL StatusWindow)
{
    ShowWindow(hWndProgressDlg, SW_SHOW);
    if (hWndProgressBar && hWndProgressText) {
        SendMessageLX(hWndProgressText, WM_SETTEXT, 0, Task);
        SendMessageW(hWndProgressBar, PBM_SETRANGE, 0, MAKELONG(0, 100));
        UpdateWindow(hWndProgressDlg);
        UpdateWindow(hWndProgressText);
        UpdateWindow(hWndProgressText);
        MSG Message;
        while (PeekMessageW(&Message, hWndProgressDlg, 0, 0, PM_REMOVE)) {
            TranslateMessage(&Message);
            DispatchMessageW(&Message);
        }
    }
    GIsSlowTask = ++SlowTaskCount > 0;
}

// FProgressWindow::StatusUpdatef: writes a line of text and moves the progress bar.
UBOOL __cdecl FProgressWindow::StatusUpdatef(INT Numerator, INT Denominator,
                                             const TCHAR *Format, ...)
{
    TCHAR Text[4096];
    _vsnwprintf(Text, 4096, Format, (char *)(&Format + 1));
    if (GIsSlowTask && hWndProgressBar && hWndProgressText) {
        SendMessageLX(hWndProgressText, WM_SETTEXT, 0, Text);
        SendMessageW(hWndProgressBar, PBM_SETPOS,
                     Denominator ? 100 * Numerator / Denominator : 0, 0);
        UpdateWindow(hWndProgressDlg);
        UpdateWindow(hWndProgressText);
        UpdateWindow(hWndProgressBar);
        MSG Message;
        while (PeekMessageW(&Message, hWndProgressDlg, 0, 0, PM_REMOVE)) {
            TranslateMessage(&Message);
            DispatchMessageW(&Message);
        }
    }
    return 1;
}
