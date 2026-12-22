// versus_actor_map_name.cpp -- the native that steps through the maps on disk
#include "versus_array_storage.h"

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

template <class T> class TArray : public FArray {
public:
    TArray() {}
    __forceinline ~TArray() { Remove(0, ArrayNum); }
    T &operator()(INT Index) { return static_cast<T *>(Data)[Index]; }
    INT Num() const { return ArrayNum; }
    INT Add(INT Count = 1)
    {
        INT Index = ArrayNum;
        if ((ArrayNum += Count) > ArrayMax) {
            ArrayMax = ArrayNum + 3 * ArrayNum / 8 + 32;
            if (!Data)
                Data = GMalloc->Malloc(ArrayMax * sizeof(T), L"FArray::Add");
            else
                Data = GMalloc->Realloc(Data, ArrayMax * sizeof(T), L"FArray");
        }
        return Index;
    }
    void Remove(INT Index, INT Count)
    {
        for (INT i = Index; i < Index + Count; i++)
            (&(*this)(i))->~T();
        FArray::Remove(Index, Count, sizeof(T));
    }
};

template <class T> inline void *operator new(unsigned int, TArray<T> &Array)
{
    INT Index = Array.Add();
    return &Array(Index);
}

class FString : public TArray<TCHAR> {
public:
    FString() {}
    FString(const FString &Other);
    FString(const TCHAR *In);
    ~FString()
    {
        ArrayNum = 0;
        if (Data) {
            GMalloc->Free(Data);
            Data = 0;
            ArrayMax = 0;
        }
    }
    FString &operator=(const TCHAR *Other);
    FString &operator=(const FString &Other);
    const TCHAR *operator*() const { return Num() ? static_cast<const TCHAR *>(Data) : L""; }
    INT Len() const { return Num() ? Num() - 1 : 0; }
    FString Right(INT Count) const;
    INT InStr(const TCHAR *Find) const
    {
        const TCHAR *Found = appStrstr(**this, Find);
        return Found ? Found - **this : -1;
    }
    static FString __cdecl Printf(const TCHAR *Format, ...);
};

class FFileManager {
public:
    virtual void Virtual0() = 0;
    virtual void Virtual1() = 0;
    virtual void Virtual2() = 0;
    virtual void Virtual3() = 0;
    virtual void Virtual4() = 0;
    virtual void Virtual5() = 0;
    virtual void Virtual6() = 0;
    virtual void Virtual7() = 0;
    virtual void Virtual8() = 0;
    virtual void Virtual9() = 0;
    virtual void Virtual10() = 0;
    virtual void Virtual11() = 0;
    virtual TArray<FString> FindFiles(const TCHAR *Pattern, UBOOL bFiles, UBOOL bDirectories) = 0;
};
extern FFileManager *GFileManager;

// The part of the platform's settings that says where packages live.
struct FPlatformInfo_46cc {
    BYTE            unk_0[0x5c];
    TArray<FString> Paths;
};
extern FPlatformInfo_46cc *GPlatformInfo;

// Only the member used here is declared.
struct FURL {
    static FString DefaultMapExt;
};

extern TCHAR UserPath[];           // the user's own folder, or empty

struct FFrame;

class UObject {};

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
