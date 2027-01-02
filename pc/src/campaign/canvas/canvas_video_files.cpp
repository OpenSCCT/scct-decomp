// canvas_video_files.cpp -- UCanvas::VideoOpen and the plain text it hands to the video library
#include "ucanvas.h"
#include "../core/app_text.h"
#include "../core/fstring_inline.h"
#include "../render/render_device.h"

extern ANSICHAR GVideoFileName[256];                   // 0x111fa3a8, the file of the open video; the name is invented

// A character as ANSI text has it, 127 where that has none. The name is invented, the code is at 0x148880.
inline INT ToAnsi(TCHAR Ch)
{
    return Ch < 0x100 ? Ch : 0x7f;
}

// CopyToAnsi
//
// Writes a text as plain characters (called by UCanvas::VideoOpen; the name is invented).
void CopyToAnsi(FString Text, ANSICHAR *Dest)
{
    TCHAR Ch;
    const TCHAR *Src = *Text;
    while ((Ch = *Src) != 0) {
        *Dest++ = ToAnsi(Ch);
        Src++;
    }
    *Dest = 0;
}

// UCanvas::VideoOpen
//
// Opens a video; a name without a folder is looked up in the folder of the videos (slot 33 of UCanvas, called by
// execVideoOpen).
void UCanvas::VideoOpen(FString &Name, INT Option1, INT Option2, INT Option3, INT Option4)
{
    FString FileName;
    if (Name.InStr(L"\\") == -1 && Name.InStr(L"/") == -1 && Name.InStr(L":") == -1) {
        FileName = L"..\\";
        FileName += appDataFolder();
        FileName += L"videos\\";
    }
    FileName += Name;
    CopyToAnsi(FileName, GVideoFileName);
    Viewport->RenDev->CloseVideo(this);
    Viewport->RenDev->OpenVideo(this, GVideoFileName, Option1, Option2, Option3, Option4);
}
