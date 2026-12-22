// versus_file_manager_generic.cpp -- making and deleting whole directory trees
#include "versus_build.h"

typedef int INT;
typedef unsigned long DWORD;
typedef DWORD UBOOL;
typedef unsigned short TCHAR;

#define TEXT(s) L##s
#define ARRAY_COUNT(Array) (sizeof(Array) / sizeof((Array)[0]))

extern "C" {
__declspec(dllimport) unsigned int __cdecl wcslen(const TCHAR *Text);
__declspec(dllimport) TCHAR *__cdecl wcschr(const TCHAR *Text, TCHAR Character);
__declspec(dllimport) int __cdecl _wcsicmp(const TCHAR *A, const TCHAR *B);
}
inline INT appStrlen(const TCHAR *Text) { return wcslen(Text); }
inline INT appStricmp(const TCHAR *A, const TCHAR *B) { return _wcsicmp(A, B); }
inline const TCHAR *appStrchr(const TCHAR *Text, INT Character) { return wcschr(Text, Character); }
inline TCHAR appToUpper(TCHAR c) { return (c < 'a' || c > 'z') ? c : c + 'A' - 'a'; }
inline TCHAR appToLower(TCHAR c) { return (c < 'A' || c > 'Z') ? c : c + 'a' - 'A'; }

class FMalloc {
public:
    virtual void *Malloc(DWORD Count, const TCHAR *Tag);
    virtual void *Realloc(void *Original, DWORD Count, const TCHAR *Tag);
    virtual void Free(void *Original);
};
extern FMalloc *GMalloc;

class FArray {
public:
    void *Data;
    INT ArrayNum;
    INT ArrayMax;

    FArray() : Data(0), ArrayNum(0), ArrayMax(0) {}
    ~FArray()
    {
        if (Data) {
            GMalloc->Free(Data);
            Data = 0;
        }
        ArrayNum = ArrayMax = 0;
    }
    INT Num() const { return ArrayNum; }
    INT Add(INT Count, INT ElementSize);
    void Empty(INT ElementSize, INT Slack);
    void Remove(INT Index, INT Count, INT ElementSize);
};

template<class T> class TArray : public FArray {
public:
    TArray() {}
    TArray(const TArray &Other);
    ~TArray() { Remove(0, ArrayNum); }
    T &operator()(INT Index) { return ((T *)Data)[Index]; }
    const T &operator()(INT Index) const { return ((T *)Data)[Index]; }
    void Remove(INT Index, INT Count = 1)
    {
        for (INT i = Index; i < Index + Count; i++)
            (&(*this)(i))->~T();
        FArray::Remove(Index, Count, sizeof(T));
    }
    void Empty(INT Slack = 0);
    TArray &operator=(const TArray &Other)
    {
        if (this != &Other) {
            Empty(Other.ArrayNum);
            for (INT i = 0; i < Other.ArrayNum; i++)
                new (*this) T(Other(i));
        }
        return *this;
    }
};

template<class T> void TArray<T>::Empty(INT Slack)
{
    for (INT i = 0; i < ArrayNum; i++)
        (&(*this)(i))->~T();
    FArray::Empty(sizeof(T), Slack);
}

template<class T> inline void *operator new(unsigned int Size, TArray<T> &Array)
{
    INT Index = Array.FArray::Add(1, sizeof(T));
    return &Array(Index);
}

class FString {
public:
    TCHAR *Data;
    INT ArrayNum;
    INT ArrayMax;

    FString(const FString &Other);
    FString(const TCHAR *In);
    ~FString();
    const TCHAR *operator*() const { return ArrayNum ? Data : TEXT(""); }
    FString &operator+=(const TCHAR *Text);
    FString &operator*=(const TCHAR *Text)
    {
        if (ArrayNum > 1 && Data[ArrayNum - 2] != '\\')
            *this += TEXT("\\");
        return *this += Text;
    }
    FString operator*(const TCHAR *Text) const;
    FString operator*(const FString &Text) const;
};

// The path join operators, recorded from versus_string_path_join.cpp.
FString FString::operator*(const TCHAR *Text) const
{
    return FString(*this) *= Text;
}

FString FString::operator*(const FString &Text) const
{
    return operator*(*Text);
}

class FFileManagerGeneric {
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual UBOOL Delete(const TCHAR *Filename, UBOOL RequireExists, UBOOL EvenReadOnly);
    virtual void VirtualSlot6();
    virtual void VirtualSlot7();
    virtual void VirtualSlot8();
    virtual void VirtualSlot9();
    virtual UBOOL MakeDirectory(const TCHAR *Path, UBOOL Tree);
    virtual UBOOL DeleteDirectory(const TCHAR *Path, UBOOL RequireExists, UBOOL Tree);
    virtual TArray<FString> FindFiles(const TCHAR *Filename, UBOOL Files, UBOOL Directories);

    UBOOL IsDrive(const TCHAR *Path);
};

extern const TCHAR AllFilesText[];          // "*"
extern const TCHAR EmptyText[];             // ""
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

// FFileManagerGeneric::DeleteDirectory: deletes a directory's files and directories, then itself.
UBOOL FFileManagerGeneric::DeleteDirectory(const TCHAR *Path, UBOOL RequireExists, UBOOL Tree)
{
    if (!appStrlen(Path))
        return 0;
    FString Spec = FString(Path) * AllFilesText;
    TArray<FString> List = FindFiles(*Spec, 1, 0);
    for (INT i = 0; i < List.Num(); i++)
        if (!Delete(*(FString(Path) * List(i)), 1, 1))
            return 0;
    List = FindFiles(*Spec, 0, 1);
    for (INT j = 0; j < List.Num(); j++)
        if (!DeleteDirectory(*(FString(Path) * List(j)), 1, 1))
            return 0;
    return DeleteDirectory(Path, RequireExists, 0);
}

// Whether a path names a drive, a network share or a root; recorded from versus_vd3r_item_0037.cpp.
__declspec(noinline) UBOOL FFileManagerGeneric::IsDrive(const TCHAR *Path)
{
    if (appStricmp(Path, EmptyText) == 0)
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
inline void *operator new(unsigned int, void *Memory) { return Memory; }
void Escape(void *);
void MayThrow(void *);
TArray<FString> MakeList();
FFileManagerGeneric *Driver_9160(void *Memory, TArray<FString> &Dest, FString *Out,
                                 const FString &A, const FString &B)
{
    Escape(&GMalloc);
    FFileManagerGeneric *Manager = new (Memory) FFileManagerGeneric;
    Escape(Manager);
    Dest = MakeList();
    TArray<FString> Lists[2];
    MayThrow(Lists);
    Out[0] += *(A * B);
    Out[1] += *(B * A);
    return Manager;
}
