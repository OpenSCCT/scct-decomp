// versus_profile_directory.cpp -- where the players' profiles are kept
#include "versus_core_natives.h"

typedef unsigned int UINT;

extern "C" {
__declspec(dllimport) TCHAR *__cdecl wcscpy(TCHAR *Dest, const TCHAR *Src);
__declspec(dllimport) TCHAR *__cdecl wcscat(TCHAR *Dest, const TCHAR *Src);
__declspec(dllimport) int __cdecl _mkdir(const ANSICHAR *Path);
__declspec(dllimport) INT __stdcall WideCharToMultiByte(UINT CodePage, DWORD Flags,
    const TCHAR *Src, INT SrcLen, ANSICHAR *Dest, INT DestLen, const ANSICHAR *Default,
    INT *UsedDefault);
__declspec(dllimport) long __stdcall SHGetFolderPathA(void *Owner, INT Folder, void *Token,
    DWORD Flags, ANSICHAR *Path);
void *__cdecl _alloca(unsigned int Size);
}

enum { CSIDL_COMMON_APPDATA = 0x23 };

// The count of characters a wide string converts to, terminator included.
inline INT winGetSizeANSI(const TCHAR *Text)
{
    return WideCharToMultiByte(0, 0, Text, -1, 0, 0, 0, 0);
}

// Converts a wide string into the given buffer.
inline ANSICHAR *winToANSI(ANSICHAR *Dest, const TCHAR *Text, INT Count)
{
    WideCharToMultiByte(0, 0, Text, -1, Dest, Count, 0, 0);
    return Dest;
}

#define appAlloca(size) ((size == 0) ? 0 : _alloca((size + 7) & ~7))
#define TCHAR_TO_ANSI(str) \
    winToANSI((ANSICHAR *)appAlloca(winGetSizeANSI(str)), str, winGetSizeANSI(str))

extern TCHAR GProfileDirectory[];       // 0x10c91d40, name invented
extern TCHAR GUbiAccountsDir[];

// MakeProfileDirectory: creates the folder of the saved games, one level at a time. The name is
// ours.
void MakeProfileDirectory()
{
    ANSICHAR Folder[300];
    SHGetFolderPathA(0, CSIDL_COMMON_APPDATA, 0, 0, Folder);
    appFromAnsi(Folder, GProfileDirectory);
    wcscat(GProfileDirectory, L"\\Ubisoft");
    _mkdir(TCHAR_TO_ANSI(GProfileDirectory));
    wcscat(GProfileDirectory, L"\\Tom Clancy's Splinter Cell Chaos Theory");
    _mkdir(TCHAR_TO_ANSI(GProfileDirectory));
    wcscpy(GUbiAccountsDir, GProfileDirectory);
    wcscat(GProfileDirectory, L"\\Saved Games");
    _mkdir(TCHAR_TO_ANSI(GProfileDirectory));
    wcscat(GProfileDirectory, L"\\Versus");
    _mkdir(TCHAR_TO_ANSI(GProfileDirectory));
}

// Scaffolding for the link, not part of the unit.
void Driver_profile_directory()
{
    MakeProfileDirectory();
}
