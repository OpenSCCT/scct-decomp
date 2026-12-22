// versus_app_strihash_link.cpp -- appStrihash, linked in as context
//
// The body follows the unit versus-vd-f6b0. Retail calls it from many places, too many to inline;
// noinline stands for the callers this link does not have. Never a unit of its own.
typedef unsigned long DWORD;
typedef unsigned short TCHAR;
typedef unsigned char BYTE;

extern DWORD GCRCTable[256];
inline TCHAR appToUpper(TCHAR Ch) { return Ch < 'a' || Ch > 'z' ? Ch : TCHAR(Ch + 'A' - 'a'); }

// appStrihash
__declspec(noinline) DWORD appStrihash(const TCHAR *Text)
{
    DWORD Hash = 0;
    while (*Text) {
        TCHAR Ch = appToUpper(*Text++);
        BYTE B = static_cast<BYTE>(Ch);
        Hash = ((Hash >> 8) & 0x00ffffff) ^ GCRCTable[(Hash ^ B) & 0xff];
        B = static_cast<BYTE>(Ch >> 8);
        Hash = ((Hash >> 8) & 0x00ffffff) ^ GCRCTable[(Hash ^ B) & 0xff];
    }
    return Hash;
}
