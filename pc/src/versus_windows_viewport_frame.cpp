// versus_windows_viewport_frame.cpp -- the title of a viewport's window
#include "versus_windows_viewport.h"

INT __cdecl appSprintf(TCHAR *Dest, const TCHAR *Format, ...);

// The console whose version of the game the program shows, after the member at 0x68.
struct FPlatformInfo_46cc {
    BYTE unk_0[0x68];
    INT ShownPlatform;
};
extern FPlatformInfo_46cc *GPlatformInfo;

enum { SHOWN_PSX2 = 1, SHOWN_XBOX = 2, SHOWN_PC = 3 };
enum { WM_CHAR = 0x0102, WM_COMMAND = 0x0111 };

// Retail keeps each use of these texts in its own writable copy.
extern TCHAR GameTitle[];
extern TCHAR PSX2Format[];
extern TCHAR PSX2Version[];
extern TCHAR XBOXFormat[];
extern TCHAR XBOXVersion[];
extern TCHAR PCFormat[];
extern TCHAR PCVersion[];
extern TCHAR EmptyVersion[];

// UWindowsViewport::UpdateWindowFrame: puts the game's name and version in the title.
void UWindowsViewport::UpdateWindowFrame()
{
    if (HoldCount || !Window->hWnd || (BlitFlags & 3) || !Actor)
        return;
    TCHAR WindowName[200];
    TCHAR Version[80];
    appSprintf(WindowName, GameTitle);
    appSprintf(Version, EmptyVersion);
    switch (GPlatformInfo->ShownPlatform) {
    case SHOWN_PC:
        wcscat(WindowName, *FString::Printf(PCFormat, PCVersion));
        break;
    case SHOWN_XBOX:
        wcscat(WindowName, *FString::Printf(XBOXFormat, XBOXVersion));
        break;
    case SHOWN_PSX2:
        wcscat(WindowName, *FString::Printf(PSX2Format, PSX2Version));
        break;
    }
    Window->SetText(WindowName);
    if (ParentWindow) {
        SendMessageX(ParentWindow, WM_CHAR, 0, 0);
        PostMessageW(ParentWindow, WM_COMMAND, 0x8004, 0);
    }
}
