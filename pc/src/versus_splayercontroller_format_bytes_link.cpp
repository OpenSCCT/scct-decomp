// versus_splayercontroller_format_bytes_link.cpp -- bytes as hexadecimal text, linked in as context
//
// The body is that of the recorded unit versus-owner-text-format-bytes, on the class whose tick
// calls it. The class that declares it in the original is not recovered. Never a unit.
#include "versus_build.h"
#include "versus_core_text.h"

class ASPlayerController {
public:
    FString FormatBytes(const void *Bytes, INT Count);
};

inline TCHAR *appStrcpy(TCHAR *Dest, const TCHAR *Src)
{
    return wcscpy(Dest, Src);
}

// Appends to a string as its += does; that operator is not declared inline in this header.
static inline void AppendText(FString &Text, const TCHAR *Str)
{
    if (*Str) {
        if (Text.ArrayNum) {
            INT Index = Text.ArrayNum - 1;
            INT Count = wcslen(Str);
            Text.Add(Count, sizeof(TCHAR));
            appStrcpy(&static_cast<TCHAR *>(Text.Data)[Index], Str);
        } else {
            INT Count = wcslen(Str) + 1;
            Text.Add(Count, sizeof(TCHAR));
            appStrcpy(&static_cast<TCHAR *>(Text.Data)[0], Str);
        }
    }
}

// Two digits for each byte, 0x4e900
FString ASPlayerController::FormatBytes(const void *Bytes, INT Count)
{
    FString Result;
    FString Digits;
    for (INT i = 0; i < Count; i++) {
        INT Value = static_cast<const BYTE *>(Bytes)[i];
        Digits = FString::Printf(L"%2.2X", Value);
        AppendText(Result, *Digits);
    }
    return Result;
}

// Scaffolding for the link, not part of the unit.
void Driver_FormatBytesLink(ASPlayerController *Owner, FString *Texts, const void *Bytes, INT Count)
{
    Texts[0] = Owner->FormatBytes(Bytes, Count);
    Texts[1] = Owner->FormatBytes(Texts, Count + 1);
}
