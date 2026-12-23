// versus_actor_map_name.cpp -- the native that steps through the maps on disk
#include "../core/array_storage.h"
#include "../core/file_manager.h"
#include "../classes/object_globals.h"
#include "../object/object.h"
#include "../core/containers.h"
#include "../core/array_remove.h"
#include "../core/string_free.h"
#include "../core/string_empty.h"
#include "../core/string_in_str.h"
#include "../engine/url.h"

extern "C" {
__declspec(dllimport) TCHAR *__cdecl wcscat(TCHAR *Dest, const TCHAR *Source);
__declspec(dllimport) TCHAR *__cdecl wcsstr(const TCHAR *Text, const TCHAR *Find);
__declspec(dllimport) int __cdecl wcscmp(const TCHAR *A, const TCHAR *B);
__declspec(dllimport) int __cdecl _wcsicmp(const TCHAR *A, const TCHAR *B);
}
INT __cdecl appSprintf(TCHAR *Dest, const TCHAR *Format, ...);

inline TCHAR *appStrcat(TCHAR *Dest, const TCHAR *Source) { return wcscat(Dest, Source); }
inline TCHAR *appStrstr(const TCHAR *Text, const TCHAR *Find) { return wcsstr(Text, Find); }
inline INT appStrcmp(const TCHAR *A, const TCHAR *B) { return wcscmp(A, B); }
inline INT appStricmp(const TCHAR *A, const TCHAR *B) { return _wcsicmp(A, B); }

template<class T> __forceinline TArray<T>::~TArray() { Remove(0, ArrayNum); }

// Adds one item in line, where the other callers of FArray::Add keep the call. The name is invented.
template<class T> inline INT AddOne(TArray<T> &Array)
{
    INT Index = Array.ArrayNum;
    if ((Array.ArrayNum += 1) > Array.ArrayMax) {
        Array.ArrayMax = Array.ArrayNum + 3 * Array.ArrayNum / 8 + 32;
        if (!Array.Data)
            Array.Data = GMalloc->Malloc(Array.ArrayMax * sizeof(T), L"FArray::Add");
        else
            Array.Data = GMalloc->Realloc(Array.Data, Array.ArrayMax * sizeof(T), L"FArray");
    }
    return Index;
}

template <class T> inline void *operator new(unsigned int, TArray<T> &Array)
{
    INT Index = AddOne(Array);
    return &Array(Index);
}

// The part of the platform's settings that says where packages live.
struct FPlatformInfo_46cc {
    BYTE            unk_0[0x5c];
    TArray<FString> Paths;
};
extern FPlatformInfo_46cc *GPlatformInfo;

struct FFrame;

typedef void (UObject::*Native)(FFrame &Stack, void *const Result);
extern Native GNatives[];       // indexed by bytecode token

// The state of one executing script function.
struct FFrame {
    // Executes one bytecode expression and stores its value in Result.
    void Step(UObject *Context, void *const Result)
    {
        INT B = *Code++;
        (Context->*GNatives[B])(*this, Result);
    }

    void    *VTable;
    void    *Node;
    UObject *Object;
    BYTE    *Code;
};

// Engine.Actor. Only the native defined here is declared.
class AActor : public UObject {
public:
    void execGetMapName(FFrame &Stack, void *const Result);
};

// AActor::execGetMapName
// Returns the map Dir places away from MapName among the map files on the search paths. The
// parameter names are the script function's; NameEnding is in fact the start of the file names.
void AActor::execGetMapName(FFrame &Stack, void *const Result)
{
    FString NameEnding;
    Stack.Step(Stack.Object, &NameEnding);
    FString MapName;
    Stack.Step(Stack.Object, &MapName);
    INT Dir = 0;
    Stack.Step(Stack.Object, &Dir);
    Stack.Code++;

    *(FString *)Result = L"";

    TArray<FString> MapNames;
    TCHAR Wildcard[256];
    appSprintf(Wildcard, L"*.%s", *FURL::DefaultMapExt);
    for (INT bUser = 0; bUser < (UserPath[0] != 0) + 1; bUser++) {
        for (INT i = 0; i < GPlatformInfo->Paths.Num(); i++) {
            // Only the search paths that hold maps.
            if (appStrstr(*GPlatformInfo->Paths(i), Wildcard)) {
                TCHAR Path[256] = L"";
                if (bUser) {
                    appStrcat(Path, UserPath);
                    appStrcat(Path, L"System\\");
                }
                appStrcat(Path, *GPlatformInfo->Paths(i));
                *appStrstr(Path, Wildcard) = 0;
                appStrcat(Path, *NameEnding);
                appStrcat(Path, Wildcard);
                TArray<FString> Files = GFileManager->FindFiles(Path, 1, 0);
                for (INT j = 0; j < Files.Num(); j++) {
                    INT k;
                    for (k = 0; k < MapNames.Num(); k++)
                        if (appStricmp(*MapNames(k), *Files(j)) == 0)
                            break;
                    if (k == MapNames.Num())
                        new (MapNames) FString(Files(j));
                }
            }
        }
    }

    // Strip the folders.
    FString Slash = FString::Printf(L"\\");
    INT i;
    for (i = 0; i < MapNames.Num(); i++)
        while (MapNames(i).InStr(*Slash) >= 0) {
            INT NameStart = MapNames(i).InStr(*Slash) + 1;
            MapNames(i) = MapNames(i).Right(MapNames(i).Len() - NameStart);
        }

    for (i = 0; i < MapNames.Num(); i++) {
        if (appStrcmp(*MapNames(i), *MapName) == 0) {
            INT Offset = i + Dir;
            if (Offset < 0)
                Offset = MapNames.Num() - 1;
            else if (Offset >= MapNames.Num())
                Offset = 0;
            *(FString *)Result = MapNames(Offset);
            return;
        }
    }
    if (MapNames.Num() > 0)
        *(FString *)Result = MapNames(0);
    else
        *(FString *)Result = FString(L"");
}
