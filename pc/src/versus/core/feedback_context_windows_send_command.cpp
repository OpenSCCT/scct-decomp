// feedback_context_windows_send_command.cpp -- FFeedbackContextWindows::SendCommand,
// FCommandParams::~FCommandParams

#include "../lib/unicows/thunks.h"
#include "../build.h"
#include "../../unreal_types.h"
#include "memory_allocator.h"
#include "containers.h"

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
