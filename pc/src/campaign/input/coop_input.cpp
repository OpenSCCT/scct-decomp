// coop_input.cpp -- the log of the input of a co-op session. The texts are made, but nothing writes them any more.
#include "../core/app_strings.h"
#include "../object/object_enums.h"
#include "coop_input.h"

// LogRecordedInput: makes the text for keys that are sent. The name is invented.
void LogRecordedInput(DWORD Keys, INT Action)
{
    TCHAR ActionName[12];
    TCHAR Text[128];
    if (Keys) {
        switch (Action) {
            case IST_None:
                appStrcpy(ActionName, L"[None    ]");
                break;
            case IST_Press:
                appStrcpy(ActionName, L"[Pressed ]");
                break;
            case IST_Hold:
                appStrcpy(ActionName, L"[Hold    ]");
                break;
            case IST_Release:
                appStrcpy(ActionName, L"[Released]");
                break;
            case IST_Axis:
                appStrcpy(ActionName, L"[Axis    ]");
                break;
        }
        appSprintf(Text, L"[Record Input] %s : 0x%x, CS: %d, IS: %d ", ActionName, Keys, GCoopStepClock->CurrentStep,
                   GCoopStepClock->InputStep);
    }
}

// LogPlayedInput: makes the text for keys that are played. The name is invented.
void LogPlayedInput(DWORD Keys, UBOOL bRemote, INT Action)
{
    TCHAR ActionName[12];
    TCHAR Origin[12];
    TCHAR Text[128];
    if (Keys && GCoopStepClock) {
        switch (Action) {
            case IST_None:
                appStrcpy(ActionName, L"[None    ]");
                break;
            case IST_Press:
                appStrcpy(ActionName, L"[Pressed ]");
                break;
            case IST_Hold:
                appStrcpy(ActionName, L"[Hold    ]");
                break;
            case IST_Release:
                appStrcpy(ActionName, L"[Released]");
                break;
            case IST_Axis:
                appStrcpy(ActionName, L"[Axis    ]");
                break;
        }
        if (bRemote) {
            appStrcpy(Origin, L"[Remote]");
        } else {
            appStrcpy(Origin, L"[Local ]");
        }
        appSprintf(Text, L"[Play Input] %s %s : 0x%x, CS: %d", Origin, ActionName, Keys, GCoopStepClock->CurrentStep);
    }
}
