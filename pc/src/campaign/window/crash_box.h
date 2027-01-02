// crash_box.h -- the dialog that shows a critical error, and the output device that opens it
#ifndef CAMPAIGN_WINDOW_CRASH_BOX_H
#define CAMPAIGN_WINDOW_CRASH_BOX_H

#include "dialog.h"
#include "../core/output_device.h"

extern UBOOL GIsGuarded;                    // 0x112327b0, name invented

// The dialog of a critical error (table 0x110ba7b8). The class name is a text of the executable, the names of the
// members are those of Versus.
class WCrashBoxDialog : public WDialog {
public:
    WCrashBoxDialog(const TCHAR *InCaption, const TCHAR *InMessage);
    ~WCrashBoxDialog();
    virtual const TCHAR *GetPackageName();
    virtual void GetWindowClassName(TCHAR *Result);
    virtual void OnCopy();
    virtual void OnInitDialog();
    void OnOk();                            // 0x1bb70, name invented
    void OnCopyButton();                    // 0x1bb80, name invented
    void OnReport();                        // 0x1bb90, name invented

    WEdit Display;
    WCoolButton OkButton;
    WCoolButton CopyButton;
    WCoolButton ReportButton;
    FString Caption;
    FString Message;
};

// Takes in the text of a critical error and ends the program (table 0x110b7c34). The names are those of Versus.
class FOutputDeviceWindowsError : public FOutputDevice {
public:
    FOutputDeviceWindowsError() : ErrorPos(0), ErrorType(NAME_None) {}      // 0x8750
    virtual void Serialize(const TCHAR *Text, EName Event);
    virtual void HandleError();

    INT ErrorPos;
    EName ErrorType;
};

#endif // CAMPAIGN_WINDOW_CRASH_BOX_H
