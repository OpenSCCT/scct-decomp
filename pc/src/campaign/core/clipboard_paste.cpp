// clipboard_paste.cpp -- the text that the clipboard of Windows holds
#include "containers.h"
#include "fstring_inline.h"
#include "platform_windows.h"

__declspec(dllimport) HANDLE __stdcall GetClipboardData(UINT Format);

// A byte of a one-byte text as a character. The name is invented.
inline TCHAR FromAnsi(ANSICHAR Ch)
{
    return (BYTE)Ch;
}

// appClipboardPaste (0x3d29f0): the text of the clipboard, or an empty one. The name is that of Versus.
FString appClipboardPaste()
{
    FString Result;
    if (OpenClipboard(GetActiveWindow())) {
        HANDLE Memory;
        if (GUnicode && GUnicodeOS && (Memory = GetClipboardData(CF_UNICODETEXT)) != 0) {
            Result = (TCHAR *)Memory;
        } else {
            Memory = GetClipboardData(CF_TEXT);
            if (Memory) {
                const ANSICHAR *Text = (const ANSICHAR *)Memory;
                INT Length = 0;
                while (Text[Length])
                    Length++;
                TArray<TCHAR> Wide(Length + 1);
                for (INT i = 0; i < Wide.Num(); i++)
                    Wide(i) = FromAnsi(Text[i]);
                Result = &Wide(0);
            } else {
                Result = L"";
            }
        }
        CloseClipboard();
    } else {
        Result = L"";
    }
    return Result;
}
