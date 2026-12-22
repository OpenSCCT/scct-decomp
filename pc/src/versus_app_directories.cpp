// versus_app_directories.cpp -- the program's folder and the name of its package
#include "versus_build.h"
#include "unreal_types.h"

extern "C" {
__declspec(dllimport) unsigned int __cdecl wcslen(const TCHAR *Text);
__declspec(dllimport) TCHAR *__cdecl wcscpy(TCHAR *Dest, const TCHAR *Source);
__declspec(dllimport) TCHAR *__cdecl wcschr(const TCHAR *Text, TCHAR Character);
}
extern "C" __declspec(dllimport) DWORD __stdcall GetModuleFileNameW(void *Module, TCHAR *Filename,
                                                                    DWORD Size);

inline INT appStrlen(const TCHAR *Text) { return wcslen(Text); }
inline TCHAR *appStrcpy(TCHAR *Dest, const TCHAR *Source) { return wcscpy(Dest, Source); }
inline TCHAR *appStrchr(const TCHAR *Text, INT Character) { return wcschr(Text, Character); }

extern void *hInstance;
extern const TCHAR GPackage[];              // "SplinterCell2"

// The path separator: retail keeps one copy of the text for each use.
extern const TCHAR BaseDirSeparator[2];     // "\\"
extern const TCHAR PackageSeparator[];      // "\\"
extern const TCHAR PackageSeparator2[];     // "\\"

// The function's own buffer, declared outside it so that the link names it.
extern TCHAR BaseDirResult[256];

// appBaseDir: the folder the program was started from, with its trailing separator.
const TCHAR *appBaseDir()
{
    TCHAR *const Result = BaseDirResult;
    if (!Result[0]) {
        GetModuleFileNameW(hInstance, Result, 256);
        INT i;
        for (i = appStrlen(Result) - 1; i > 0; i--)
            if (Result[i - 1] == BaseDirSeparator[0] || Result[i - 1] == '/')
                break;
        Result[i] = 0;
    }
    return Result;
}

// appPackage: the package's file name, without folder and extension.
const TCHAR *appPackage()
{
    static TCHAR Result[256] = L"";
    if (!Result[0]) {
        TCHAR Tmp[256], *End = Tmp;
        appStrcpy(Tmp, GPackage);
        while (appStrchr(End, PackageSeparator[0]))
            End = appStrchr(End, PackageSeparator2[0]) + 1;
        while (appStrchr(End, '/'))
            End = appStrchr(End, '/') + 1;
        if (appStrchr(End, '.'))
            *appStrchr(End, '.') = 0;
        appStrcpy(Result, End);
    }
    return Result;
}
