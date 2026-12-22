// versus_to_ansi_link.cpp -- appToAnsi, linked in as context
//
// The body follows the unit versus-vd-14120. Retail calls it from many places, too many to inline;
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

// appToAnsi
__declspec(noinline) ANSICHAR *__cdecl appToAnsi(const TCHAR *Str, ANSICHAR *ACh)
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

// Retail's appToAnsi has the ordinary convention: something takes its address or calls it from
// code compiled without link-time code generation.
extern void *GToAnsiAddress;
void Driver_ToAnsi()
{
    GToAnsiAddress = (void *)&appToAnsi;
}
