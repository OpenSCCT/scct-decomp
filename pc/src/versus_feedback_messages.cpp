// versus_feedback_messages.cpp -- the messages and commands of the progress window
//
// The other members of the class are units of versus_feedback_windows.cpp.
#include "versus_build.h"
#include "unreal_types.h"
#include "versus_message_box.h"
#include "versus_core_globals.h"
#include "versus_progress_window.h"

typedef struct HWND__ *HWND;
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
