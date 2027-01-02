// crash_box.cpp -- what the program does after a critical error
//
// The names of the functions are those of Versus unless a comment says otherwise.
#include "crash_box.h"
#include "window_resources.h"
#include "terminal.h"
#include "../core/app_exit.h"
#include "../core/app_text.h"
#include "../core/config_cache.h"
#include "../core/platform_windows.h"
#include "../core/program_state.h"
#include "../engine/editor_globals.h"
#include "../input/input_globals.h"
#include "../object/object.h"

extern "C" __declspec(dllimport) BOOL __stdcall MessageBeep(UINT Type);

#define MB_ICONERROR 0x0010
#define MB_TASKMODAL 0x2000
#define DIALOG_CRASH_BOX 151            // a resource of the module, name invented
#define ENGINE_VERSION 829
#define EDIT_MESSAGE 1000               // the controls of the dialog, names invented
#define BUTTON_OK 1
#define BUTTON_COPY 2
#define BUTTON_REPORT 3

// FOutputDeviceWindowsError::Serialize: keeps the first error, then unwinds or leaves.
void FOutputDeviceWindowsError::Serialize(const TCHAR *Text, EName Event)
{
    GetLastError();
    if (!GIsCriticalError) {
        GIsCriticalError = 1;
        ErrorType = Event;
        UObject::StaticShutdownAfterError();
        appStrncpy(GErrorHist, Text, ARRAY_COUNT(GErrorHist));
        appStrncat(GErrorHist, L"\r\n\r\n", ARRAY_COUNT(GErrorHist));
        ErrorPos = appStrlen(GErrorHist);
        if (GIsGuarded) {
            const TCHAR *History = LocalizeError("History", L"Core", 0);
            appStrncat(GErrorHist, History, ARRAY_COUNT(GErrorHist));
            appStrncat(GErrorHist, L": ", ARRAY_COUNT(GErrorHist));
        } else {
            HandleError();
        }
    }
    if (GIsGuarded)
        throw 1;
    appRequestExit(1);
}

// FOutputDeviceWindowsError::HandleError: ends the use of objects, then shows the error.
void FOutputDeviceWindowsError::HandleError()
{
    try {
        GIsGuarded = 0;
        GUnk_112327b4 = 0;
        GIsCriticalError = 1;
        GLogHook = 0;
        UObject::StaticShutdownAfterError();
        GErrorHist[ErrorType == NAME_FriendlyError ? ErrorPos : ARRAY_COUNT(GErrorHist) - 1] = 0;
        if (GIsClient || GIsEditor || !GIsStarted) {
            try {
                WCrashBoxDialog Dialog(GConfig ? LocalizeError(L"Critical", L"Window", 0)
                    : L"Critical Error At Startup", GErrorHist);
                GIsCriticalError = 0;
                Dialog.DoModal(hInstanceWindow);
                GIsCriticalError = 1;
            } catch (...) {
                MessageBoxW(0, GErrorHist, GConfig ? LocalizeError(L"Critical", L"Window", 0)
                    : L"Critical Error At Startup", MB_ICONERROR | MB_TASKMODAL);
            }
        }
    } catch (...) {
    }
}

WINDOW_FUNCTIONS(WCrashBoxDialog)

// WCrashBoxDialog::OnCopy
void WCrashBoxDialog::OnCopy()
{
    appClipboardCopy(*Message);
}

// WCrashBoxDialog::WCrashBoxDialog
WCrashBoxDialog::WCrashBoxDialog(const TCHAR *InCaption, const TCHAR *InMessage)
    : WDialog(L"CrashBox", DIALOG_CRASH_BOX), Display(this, EDIT_MESSAGE),
      OkButton(this, BUTTON_OK, FDelegate(this, (TDelegate)&WCrashBoxDialog::OnOk)),
      CopyButton(this, BUTTON_COPY, FDelegate(this, (TDelegate)&WCrashBoxDialog::OnCopyButton)),
      ReportButton(this, BUTTON_REPORT, FDelegate(this, (TDelegate)&WCrashBoxDialog::OnReport)),
      Caption(InCaption), Message(InMessage)
{
}

// WCrashBoxDialog::OnOk
void WCrashBoxDialog::OnOk()
{
    CloseDialog(1);
}

// WCrashBoxDialog::OnCopyButton
void WCrashBoxDialog::OnCopyButton()
{
    OnCopy();
}

// WCrashBoxDialog::OnReport: opens the page for reports with the text, then closes.
void WCrashBoxDialog::OnReport()
{
    FString URL = FString::Printf(L"%s?version=%d&error=%s",
        Localize(L"IDDIALOG_CrashBox", L"BugReportURL", L"Window", 0, 0, 1), ENGINE_VERSION, *Message);
    TCHAR *Text = (TCHAR *)*URL;
    for (INT i = 0; i < Text[i]; i++) {
        INT Char = Text[i];
        if (Char == '\n' || Char == '\r' || Char == ' ')
            Text[i] = '+';
    }
    appLaunchURL(*URL);
    CloseDialog(1);
}

// WCrashBoxDialog::OnInitDialog
void WCrashBoxDialog::OnInitDialog()
{
    WDialog::OnInitDialog();
    ReleaseDC(hWnd, GetDC(hWnd));
    Display.SetFont(FontText);
    SetText(*Caption);
    Display.SetText(*Message);
    SetFocus(OkButton);
    MessageBeep(MB_ICONERROR);
}
