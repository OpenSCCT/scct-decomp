// guid_text.cpp -- making identifiers and printing them
#include "app_strings.h"
#include "guid.h"

// The ring of temporary buffers. The bytes show that it is local to the file of this function.
// VIEW: GStaticStrings and GStaticStringIndex, which app_text.h declares for other files
#pragma bss_seg(".bss$1")              // one section each, as the gate of this project wants private data
static TCHAR StaticStrings[256][1024];  // 0x11254f50
#pragma bss_seg(".bss$2")
static DWORD StaticStringIndex;         // 0x112d4f50
#pragma bss_seg()

// The next of the temporary buffers, empty. Versus has a function of this name.
inline TCHAR *appStaticString1024()
{
    TCHAR *Result = StaticStrings[StaticStringIndex++ & 255];
    *Result = 0;
    return Result;
}

// FGuid::String (0x3cc6c0): the identifier in 32 hexadecimal digits. The name is that of Versus.
TCHAR *FGuid::String() const
{
    TCHAR *Result = appStaticString1024();
    appSprintf(Result, L"%08X%08X%08X%08X", A, B, C, D);
    return Result;
}

// appCreateGuid (0x3d1f70): gives every new package the identifier of zeros in this build. The name is that of Versus.
FGuid appCreateGuid()
{
    FGuid Result(0, 0, 0, 0);
    return Result;
}
