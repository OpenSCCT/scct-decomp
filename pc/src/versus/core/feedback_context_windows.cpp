// feedback_context_windows.cpp -- the messages and commands of the progress window
//
// The other members of the class are units of core/feedback_windows.cpp.

#include "../build.h"
#include "../../unreal_types.h"
#include "../window/message_box.h"
#include "core_globals.h"
#include "../window/progress_window.h"
#include "../lib/unicows/thunks.h"
#include "memory_allocator.h"
#include "containers.h"
#include "windows_gdi_types.h"

enum { SW_HIDE = 0, WM_COMMAND = 0x111, IDYES = 6 };
enum { MB_YESNO = 4, MB_TASKMODAL = 0x2000 };
static const INT NAME_Event_24b = 0x24b;

extern "C" {
__declspec(dllimport) INT __stdcall ShowWindow(HWND Window, INT Command);
__declspec(dllimport) INT __cdecl _vsnwprintf(TCHAR *Dest, unsigned int Count,
                                              const TCHAR *Format, char *Arguments);
}
__declspec(dllimport) long __stdcall SendMessageX(struct HWND__ *Window, unsigned int Message,
                                                  unsigned int wParam, long lParam);

// FProgressWindow::Serialize: shows a prompt of the client in a message box
void FProgressWindow::Serialize(const TCHAR *Text, INT Event)
{
    if (Event == NAME_Event_24b && GIsClient)
        pMessageBox(0, Text, L"Warning", MB_TASKMODAL);
}

// FProgressWindow::YesNof: asks a question; the answer is no without a client
UBOOL __cdecl FProgressWindow::YesNof(const TCHAR *Format, ...)
{
    TCHAR Text[4096];
    _vsnwprintf(Text, 4096, Format, (char *)(&Format + 1));
    if (!GIsClient)
        return 0;
    return pMessageBox(0, Text, L"Question", MB_YESNO | MB_TASKMODAL) == IDYES;
}

// Four commands sent to the window at 0x1c; what they do is not known.
void FProgressWindow::SendCommand8015()
{
    SendMessageX(hWndCommands, WM_COMMAND, 0x8015, 0);
}

void FProgressWindow::SendCommand8016()
{
    SendMessageX(hWndCommands, WM_COMMAND, 0x8016, 0);
}

void FProgressWindow::SendCommand8036()
{
    SendMessageX(hWndCommands, WM_COMMAND, 0x8036, 0);
}

void FProgressWindow::SendCommand8017()
{
    SendMessageX(hWndCommands, WM_COMMAND, 0x8017, 0);
}

// FProgressWindow::EndSlowTask: hides the window after the outermost operation
void FProgressWindow::EndSlowTask()
{
    GIsSlowTask = --SlowTaskCount > 0;
    if (!GIsSlowTask)
        ShowWindow(hWndProgressDlg, SW_HIDE);
}

// A window helper that packs two values and a string into a parameter block and sends it as
// WM_COMMAND (0x111, id 0x8018) to the window at +0x1c.

extern "C" __declspec(dllimport) unsigned int __cdecl wcslen(const TCHAR *);
void appMemcpy(void *Dest, const void *Src, INT Count);

FString &FString::operator=(const TCHAR *Other)
{
    if (Other != (const TCHAR *)Data) {
        if (*Other == 0) {
            if (Data) { ArrayNum = 0; ArrayMax = 0; GMalloc->Free(Data); Data = 0; }
        } else {
            if (Data == 0) {
                ArrayMax = ArrayNum = (INT)wcslen(Other) + 1;
                Data = (TCHAR *)GMalloc->Malloc(ArrayMax * sizeof(TCHAR), L"FString::=");
            } else {
                ArrayMax = ArrayNum = (INT)wcslen(Other) + 1;
                Data = (TCHAR *)GMalloc->Realloc(Data, ArrayMax * sizeof(TCHAR), L"FArray");
            }
            appMemcpy(Data, Other, ArrayNum * sizeof(TCHAR));
        }
    }
    return *this;
}

// SendMessageW through the writable slot.

struct FCommandParams
{
    INT A;
    INT B;
    FString Text;
};

class FFeedbackContextWindows
{
public:
    char unk_0[0x1c];
    HWND hWnd;
    void SendCommand(INT A, INT B, const TCHAR *Text);
};

void FFeedbackContextWindows::SendCommand(INT A, INT B, const TCHAR *Text)
{
    FCommandParams Params;
    Params.A = A;
    Params.B = B;
    Params.Text = Text;
    slot_SendMessageW(hWnd, 0x111, 0x8018, (long)&Params);
}

// The class shows a dialog with a progress bar and a line of text. Only the slots recovered here
// are named; the class is not named in the program.

enum { SW_SHOW = 5, PM_REMOVE = 1, WM_SETTEXT = 0xc, PBM_SETRANGE = 0x401, PBM_SETPOS = 0x402 };
#define MAKELONG(Low, High) ((INT)((_WORD)(Low) | ((DWORD)(_WORD)(High) << 16)))

extern "C" {
__declspec(dllimport) INT __stdcall UpdateWindow(HWND Window);
__declspec(dllimport) INT __stdcall SendMessageW(HWND, DWORD Message, DWORD wParam, INT lParam);
__declspec(dllimport) INT __stdcall SendMessageA(HWND, DWORD Message, DWORD wParam, INT lParam);
__declspec(dllimport) INT __stdcall PeekMessageW(MSG *, HWND, DWORD First, DWORD Last, DWORD);
__declspec(dllimport) INT __stdcall TranslateMessage(const MSG *Message);
__declspec(dllimport) INT __stdcall DispatchMessageW(const MSG *Message);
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

// Scaffolding for the link, not part of the units.
void Escape(void *);
void Driver_8930(FFeedbackContextWindows *C, INT A, INT B, const TCHAR *T, FString *S)
{
    Escape(&GMalloc);
    Escape(&slot_SendMessageW);
    void (FFeedbackContextWindows::*Fn)(INT, INT, const TCHAR *) = &FFeedbackContextWindows::SendCommand;
    Escape(*(void **)&Fn);
    C->SendCommand(A, B, T);
    *S = T;
}
