// versus_gameservice_link.cpp -- link context for the game service units, never a unit of its own
//
// The bodies of appFromAnsi and appToAnsi follow the units in versus_vd2_item_0079.cpp; retail
// keeps both out of line.
#include "versus_gameservice.h"

extern DWORD    GStaticStringIndex;
extern TCHAR    GStaticStrings[256][1024];

// The next of the 256 shared string buffers, emptied.
inline TCHAR *appStaticString1024()
{
    TCHAR *Result = GStaticStrings[GStaticStringIndex++ & 0xff];
    Result[0] = 0;
    return Result;
}

__declspec(noinline) ANSICHAR *appToAnsi(const TCHAR *Str, ANSICHAR *ACh)
{
    if (!Str)
        return 0;
    ANSICHAR *UserBuffer = ACh;
    if (!ACh)
        ACh = (ANSICHAR *)appStaticString1024();
    INT i;
    for (i = 0; (UserBuffer || i < 1023) && Str[i]; i++)
        ACh[i] = (ANSICHAR)(Str[i] < 0x100 ? Str[i] : 0x7f);
    ACh[i] = 0;
    return ACh;
}
ANSICHAR *(*GLinkToAnsi)(const TCHAR *, ANSICHAR *) = &appToAnsi;

__declspec(noinline) TCHAR *appFromAnsi(const ANSICHAR *Str, TCHAR *UCh)
{
    if (!Str)
        return 0;
    TCHAR *UserBuffer = UCh;
    if (!UCh)
        UCh = appStaticString1024();
    INT i;
    for (i = 0; (UserBuffer || i < 1023) && Str[i]; i++)
        UCh[i] = (unsigned char)Str[i];
    UCh[i] = 0;
    return UCh;
}
