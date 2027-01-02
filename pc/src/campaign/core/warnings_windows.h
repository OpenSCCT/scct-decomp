// warnings_windows.h -- the feedback context of Windows: warnings, questions and the window with the progress
//
// The functions stand in the class: retail has them in the launcher, behind what it does first. The names of the class
// and its members repeat those of the Versus records where they are not marked.
#ifndef CAMPAIGN_CORE_WARNINGS_WINDOWS_H
#define CAMPAIGN_CORE_WARNINGS_WINDOWS_H

#include "app_text.h"
#include "feedback_context.h"
#include "../engine/editor_globals.h"
#include "../window/window_api.h"
#include "../windrv/windrv_globals.h"

#define MB_TASKMODAL 0x00002000
#define PM_REMOVE 1
#define SW_SHOW 5
#define PBM_SETRANGE (WM_USER + 1)
#define PBM_SETPOS (WM_USER + 2)

extern "C" {
__declspec(dllimport) BOOL __stdcall PeekMessageW(MSG *, HWND, UINT, UINT, UINT);
__declspec(dllimport) BOOL __stdcall TranslateMessage(const MSG *);
__declspec(dllimport) LONG __stdcall DispatchMessageW(const MSG *);
}

// The commands that the window of the editor gets for its list of map faults. The names are invented.
enum {
    EDITOR_ShowMapWarnings = 0x8015,
    EDITOR_HideMapWarnings = 0x8016,
    EDITOR_ClearMapWarnings = 0x8017,
    EDITOR_AddMapWarning = 0x8018
};

// The event of a text that the user has to see. Entry 794 of the name table, the name is taken over from Versus.
enum { NAME_UserPromptText = 794 };

// One line of the editor's list of map faults. The names are invented.
struct FMapWarning {
    INT Kind;
    UObject *Object;
    FString Text;
};

// 0x18 bytes, constructor 0x8850.
class FFeedbackContextWindows : public FFeedbackContext {
public:
    INT SlowTaskCount;          // 0x04
    HWND hWndProgressBar;       // 0x08
    HWND hWndProgressText;      // 0x0c
    HWND hWndProgressDlg;       // 0x10
    HWND hWndEditorFrame;       // 0x14

    FFeedbackContextWindows()
        : SlowTaskCount(0), hWndProgressBar(0), hWndProgressText(0), hWndProgressDlg(0), hWndEditorFrame(0)
    {}

    // FFeedbackContextWindows::Serialize (0x8870): shows a text that the user has to see.
    virtual void Serialize(const TCHAR *V, EName Event)
    {
        if (Event == NAME_UserPromptText && (GIsClient || GIsEditor))
            MessageBoxW(0, V, LocalizeError("Warning", L"Core", 0), MB_OK | MB_TASKMODAL);
    }

    // FFeedbackContextWindows::YesNof (0x88c0): asks the user a question. Without a window the answer is no.
    virtual UBOOL __cdecl YesNof(const TCHAR *Format, ...)
    {
        TCHAR Text[4096];
        GET_VARARGS(Text, ARRAY_COUNT(Text), Format);
        if (GIsClient || GIsEditor)
            return MessageBoxW(0, Text, LocalizeError("Question", L"Core", 0), MB_YESNO | MB_TASKMODAL) == IDYES;
        return 0;
    }

    // FFeedbackContextWindows::BeginSlowTask (0x89f0): shows the window with the progress.
    virtual void BeginSlowTask(const TCHAR *Task, UBOOL bStatusWindow)
    {
        ShowWindow(hWndProgressDlg, SW_SHOW);
        if (hWndProgressBar && hWndProgressText) {
            SendMessageTextX(hWndProgressText, WM_SETTEXT, 0, Task);
            SendMessageX(hWndProgressBar, PBM_SETRANGE, 0, 100 << 16);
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

    // FFeedbackContextWindows::EndSlowTask (0x8b40): hides the window with the progress when the last task is done.
    virtual void EndSlowTask()
    {
        GIsSlowTask = --SlowTaskCount > 0;
        if (!GIsSlowTask)
            ShowWindow(hWndProgressDlg, SW_HIDE);
    }

    // FFeedbackContextWindows::StatusUpdatef (0x8b70): shows how far the task is.
    virtual UBOOL __cdecl StatusUpdatef(INT Numerator, INT Denominator, const TCHAR *Format, ...)
    {
        TCHAR Text[4096];
        GET_VARARGS(Text, ARRAY_COUNT(Text), Format);
        if (GIsSlowTask && hWndProgressBar && hWndProgressText) {
            SendMessageTextX(hWndProgressText, WM_SETTEXT, 0, Text);
            SendMessageX(hWndProgressBar, PBM_SETPOS, Denominator ? 100 * Numerator / Denominator : 0, 0);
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
    virtual void VirtualSlot5() {}

    // FFeedbackContextWindows::VirtualSlot6 (0x8960): shows the editor's list of map faults. Nobody has read what its
    // window does with the command, so the purpose is a guess.
    virtual void VirtualSlot6() { SendMessageX(hWndEditorFrame, WM_COMMAND, EDITOR_ShowMapWarnings, 0); }

    // FFeedbackContextWindows::VirtualSlot7 (0x8990): hides that list. The purpose is a guess.
    virtual void VirtualSlot7() { SendMessageX(hWndEditorFrame, WM_COMMAND, EDITOR_HideMapWarnings, 0); }

    // FFeedbackContextWindows::VirtualSlot8 (0x89c0): empties that list. The purpose is a guess.
    virtual void VirtualSlot8() { SendMessageX(hWndEditorFrame, WM_COMMAND, EDITOR_ClearMapWarnings, 0); }

    // FFeedbackContextWindows::AddMapWarning (0xcad0): adds a line to that list.
    virtual void AddMapWarning(INT Kind, UObject *Object, const TCHAR *Text)
    {
        FMapWarning Warning;
        Warning.Kind = Kind;
        Warning.Object = Object;
        Warning.Text = Text;
        SendMessageX(hWndEditorFrame, WM_COMMAND, EDITOR_AddMapWarning, (LPARAM)&Warning);
    }
};

#endif // CAMPAIGN_CORE_WARNINGS_WINDOWS_H
