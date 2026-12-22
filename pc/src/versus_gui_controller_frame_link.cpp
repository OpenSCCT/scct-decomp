// versus_gui_controller_frame_link.cpp -- script calls of the GUI controller, linked in as context
//
// Retail keeps each of these out of line with a register convention of its own that the linker
// chooses from the body.
#include "versus_gui_controller_layout.h"

struct FGUIController_MoveFocused_Parms {
    UGUIComponent *Ctrl;
    INT            bmLeft;
    INT            bmTop;
    INT            bmWidth;
    INT            bmHeight;
    FLOAT          ClipX;
    FLOAT          ClipY;
};

struct FGUIController_OnNeedRawKeyPress_Parms {
    BYTE     NewKey;
    BITFIELD ReturnValue;
};

struct FGUIPage_ChangeHint_Parms {
    FString NewHint;
};

// UGUIController::eventMoveFocused
__declspec(noinline) void UGUIController::eventMoveFocused(UGUIComponent *Ctrl, INT bmLeft,
    INT bmTop, INT bmWidth, INT bmHeight, FLOAT ClipX, FLOAT ClipY)
{
    FGUIController_MoveFocused_Parms Parms;
    Parms.Ctrl = Ctrl;
    Parms.bmLeft = bmLeft;
    Parms.bmTop = bmTop;
    Parms.bmWidth = bmWidth;
    Parms.bmHeight = bmHeight;
    Parms.ClipX = ClipX;
    Parms.ClipY = ClipY;
    ProcessEvent(FindFunctionChecked(FName(NAME_MoveFocused), 0), &Parms, 0);
}

// UGUIController::delegateOnNeedRawKeyPress
__declspec(noinline) BITFIELD UGUIController::delegateOnNeedRawKeyPress(BYTE NewKey)
{
    FGUIController_OnNeedRawKeyPress_Parms Parms;
    Parms.NewKey = NewKey;
    Parms.ReturnValue = 0;
    ProcessDelegate(FName(NAME_OnNeedRawKeyPress), &__OnNeedRawKeyPress__Delegate, &Parms, 0);
    return Parms.ReturnValue;
}

// UGUIPage::eventChangeHint
__declspec(noinline) void UGUIPage::eventChangeHint(const FString &NewHint)
{
    FGUIPage_ChangeHint_Parms Parms;
    Parms.NewHint = NewHint;
    ProcessEvent(FindFunctionChecked(FName(NAME_ChangeHint), 0), &Parms, 0);
}

// Every map name the game found on disk.
struct FMapListManager {
    BYTE            unk_0[0x28];
    TArray<FString> Maps;

    void LoadMaps();
};

void __cdecl appStrncpy(TCHAR *Dest, const TCHAR *Src, INT Count);
void ScanMapFolder(FMapListManager *Manager);

// FAKEMATCH: the original is the 1108-byte scan of the map folders, 0xe31b0
__declspec(noinline) void FMapListManager::LoadMaps()
{
    TCHAR Buffer[512];
    appStrncpy(Buffer, L"System\\", 512);
    ScanMapFolder(this);
}

typedef unsigned int size_t;

extern "C" {
__declspec(dllimport) __declspec(nothrow) void *__stdcall GetActiveWindow();
__declspec(dllimport) __declspec(nothrow) int __stdcall OpenClipboard(void *Window);
__declspec(dllimport) __declspec(nothrow) int __stdcall EmptyClipboard();
__declspec(dllimport) __declspec(nothrow) int __stdcall CloseClipboard();
__declspec(dllimport) __declspec(nothrow) void *__stdcall SetClipboardData(unsigned int Format,
    void *Data);
__declspec(dllimport) __declspec(nothrow) void *__stdcall GlobalAlloc(unsigned int Flags,
    DWORD Size);
}

// Puts a text on the clipboard.
__declspec(noinline) __declspec(nothrow) void appClipboardCopy(const TCHAR *Text)
{
    if (OpenClipboard(GetActiveWindow())) {
        EmptyClipboard();
        void *Memory = GlobalAlloc(0x2000, sizeof(TCHAR) * (appStrlen(Text) + 1));
        appStrcpy((TCHAR *)Memory, Text);
        SetClipboardData(13, Memory);
        CloseClipboard();
    }
}
