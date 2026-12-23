// progress_window.h -- the progress window of long operations
//
// The class shows a dialog with a progress bar and a line of text. Only the slots recovered so far
// are named; the class is not named in the program.
#ifndef VERSUS_WINDOW_PROGRESS_WINDOW_H
#define VERSUS_WINDOW_PROGRESS_WINDOW_H

#include "../../unreal_types.h"

class FProgressWindow {
public:
    virtual void Serialize(const TCHAR *Text, INT Event);
    virtual void Flush();
    virtual UBOOL __cdecl YesNof(const TCHAR *Format, ...);
    virtual void BeginSlowTask(const TCHAR *Task, UBOOL StatusWindow);
    virtual void EndSlowTask();
    virtual UBOOL __cdecl StatusUpdatef(INT Numerator, INT Denominator, const TCHAR *Format, ...);
    virtual void Virtual6();
    virtual void SendCommand8015();
    virtual void SendCommand8016();
    virtual void SendCommand8036();
    virtual void SendCommand8017();

    INT unk_4[2];
    INT SlowTaskCount;
    struct HWND__ *hWndProgressBar;
    struct HWND__ *hWndProgressText;
    struct HWND__ *hWndProgressDlg;
    struct HWND__ *hWndCommands;
};

#endif
