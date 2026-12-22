// versus_crash_box_buttons.cpp -- what the critical error dialog shows and what its buttons do
#include "versus_wizard_dialog.h"

#define ENGINE_VERSION 2110

extern "C" __declspec(dllimport) INT __stdcall EndDialog(HWND Dialog, INT Result);
extern "C" __declspec(dllimport) INT __stdcall MessageBeep(UINT Type);

void appClipboardCopy(const TCHAR *Text);
void appLaunchURL(const TCHAR *URL, const TCHAR *Parms = L"", FString *Error = 0);
FString UrlEncode(const TCHAR *Text);
const TCHAR *Localize(const TCHAR *Section, const TCHAR *Key, const TCHAR *Package,
    const TCHAR *LangExt = 0, UBOOL bOptional = 0);

extern HANDLE WindowDefaultFont;

// What the report begins with. The program writes over the texts at its start; the names are ours,
// except GWindowsName's, which versus_app_os_version.cpp gives.
extern TCHAR GBuildLabel[];                 // "No Label"
extern TCHAR GWindowsName[];                // "No OS"
extern TCHAR GProcessorName[];              // "No CPU"
extern TCHAR GVideoName[];                  // "No Video"

// The dialog that reports a critical error: the text, three buttons and the two strings to show.
class WCrashBoxDialog : public WDialog {
public:
    WEdit Display;
    WCoolButton CopyButton;
    WCoolButton OkButton;
    WCoolButton CancelButton;
    FString Caption;
    FString Message;

    virtual void VirtualSlot25();
    virtual void VirtualSlot37();
    void EndDialogFalse();
};

// WCrashBoxDialog::VirtualSlot37: puts the version, the machine and the error in the text.
void WCrashBoxDialog::VirtualSlot37()
{
    WDialog::OnInitDialog();
    ReleaseDC(hWnd, GetDC(hWnd));
    WEdit &Edit = Display;
    SendMessageX(Edit, WM_SETFONT, (UINT)WindowDefaultFont, 0);
    SetText(*Caption);

    FString Text;
    Text = GBuildLabel;
    Text += L"\r\n\r\n";
    Text += L"OS: ";
    Text += GWindowsName;
    Text += L"\r\n";
    Text += L"CPU: ";
    Text += GProcessorName;
    Text += L"\r\n";
    Text += L"Video: ";
    Text += GVideoName;
    Text += L"\r\n";
    Text += L"\r\n";
    Text += *Message;
    Text += L"\r\n";
    Text += L"\r\n";
    Message = Text;
    Edit.SetText(*Message);
    SetFocus(CopyButton);
    MessageBeep(16);
}

// WCrashBoxDialog::VirtualSlot25
void WCrashBoxDialog::VirtualSlot25()
{
    appClipboardCopy(*Message);
}

// WCrashBoxDialog::EndDialogFalse: opens the page for reports with the text, then closes.
void WCrashBoxDialog::EndDialogFalse()
{
    FString URL = FString::Printf(L"%s?version=%d&error=%s",
        Localize(L"IDDIALOG_CrashBox", L"BugReportURL", L"Window"), ENGINE_VERSION,
        *UrlEncode(*Message));
    appLaunchURL(*URL);
    EndDialog(hWnd, 1);
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_CrashBox(WCrashBoxDialog *Dialog, const TCHAR *Text, FString *Error)
{
    Escape(&GMalloc);
    TDelegate Button = (TDelegate)&WCrashBoxDialog::EndDialogFalse;
    Escape(&Button);
    Dialog->WCrashBoxDialog::VirtualSlot25();
    Dialog->WCrashBoxDialog::VirtualSlot37();
    appClipboardCopy(Text);
    appLaunchURL(Text, Text + 1, Error);
    Localize(Text, Text + 1, Text + 2);
}
