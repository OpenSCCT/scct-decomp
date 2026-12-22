// versus_from_ansi_link.cpp -- appFromAnsi, linked in as context
//
// The body follows the unit versus-vd-141a0. Retail calls it from many places, too many to inline;
// noinline stands for the callers this link does not have. Never a unit of its own.

typedef int INT;
typedef unsigned long DWORD;
typedef unsigned short TCHAR;
typedef char ANSICHAR;

extern TCHAR GStaticStrings[256][1024];
extern DWORD GStaticStringIndex;

inline TCHAR *appStaticString1024()
{
    TCHAR *Result = GStaticStrings[GStaticStringIndex++ & 0xff];
    Result[0] = 0;
    return Result;
}

// appFromAnsi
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
