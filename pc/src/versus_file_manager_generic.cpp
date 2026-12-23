// versus_file_manager_generic.cpp -- making a directory path
#include "versus_build.h"
#include "unreal_types.h"
#include "versus_core_base.h"
#include "versus_windows_file_manager.h"

#define TEXT(s) L##s

extern "C" {
__declspec(dllimport) TCHAR *__cdecl wcschr(const TCHAR *Text, TCHAR Character);
__declspec(dllimport) int __cdecl _wcsicmp(const TCHAR *A, const TCHAR *B);
}
inline INT appStricmp(const TCHAR *A, const TCHAR *B) { return _wcsicmp(A, B); }
inline const TCHAR *appStrchr(const TCHAR *Text, INT Character) { return wcschr(Text, Character); }
inline TCHAR appToUpper(TCHAR c) { return (c < 'a' || c > 'z') ? c : c + 'A' - 'a'; }
inline TCHAR appToLower(TCHAR c) { return (c < 'A' || c > 'Z') ? c : c + 'a' - 'A'; }

extern const TCHAR BackslashText[];         // "\\"
extern const TCHAR NetworkRootText[];       // "\\\\"

// FFileManagerGeneric::MakeDirectory: makes each directory of a path that does not exist.
UBOOL FFileManagerGeneric::MakeDirectory(const TCHAR *Path, UBOOL Tree)
{
    INT CreateCount = 0;
    INT SlashCount = 0;
    TCHAR Full[256] = TEXT("");
    TCHAR *Ptr = Full;
    for (;; *Ptr++ = *Path++) {
        if (*Path == '\\' || *Path == 0) {
            if (SlashCount++ > 0 && !IsDrive(Full)) {
                *Ptr = 0;
                if (!MakeDirectory(Full, 0))
                    return 0;
                CreateCount++;
            }
            if (*Path == 0)
                break;
        }
    }
    return CreateCount != 0;
}

// Whether a path names a drive, a network share or a root; recorded from versus_vd3r_item_0037.cpp.
__declspec(noinline) UBOOL FFileManagerGeneric::IsDrive(const TCHAR *Path)
{
    if (appStricmp(Path, TEXT("")) == 0)
        return 1;
    else if (appToUpper(Path[0]) != appToLower(Path[0]) && Path[1] == ':' && Path[2] == 0)
        return 1;
    else if (appStricmp(Path, BackslashText) == 0)
        return 1;
    else if (appStricmp(Path, NetworkRootText) == 0)
        return 1;
    else if (Path[0] == '\\' && Path[1] == '\\' && !appStrchr(Path + 2, '\\'))
        return 1;
    else if (Path[0] == '\\' && Path[1] == '\\' && appStrchr(Path + 2, '\\') &&
             !appStrchr(appStrchr(Path + 2, '\\') + 1, '\\'))
        return 1;
    else
        return 0;
}

// Scaffolding for the link, not part of the unit.
#include "versus_file_manager_scaffold.h"
inline void *operator new(unsigned int, void *Memory) { return Memory; }
void Escape(void *);
FFileManagerGeneric *Driver_9160(void *Memory)
{
    FFileManagerGeneric *Manager = new (Memory) FScaffoldFileManager;
    Escape(Manager);
    return Manager;
}
