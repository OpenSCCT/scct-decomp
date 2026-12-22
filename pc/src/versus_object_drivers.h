// versus_object_drivers.h -- what the reader of the packages' .int files works with
//
// Its arrays and strings carry the destructors that retail's code shows.
#ifndef VERSUS_OBJECT_DRIVERS_H
#define VERSUS_OBJECT_DRIVERS_H

typedef int INT;
typedef unsigned long DWORD;
typedef DWORD UBOOL;
typedef unsigned char BYTE;
typedef unsigned short TCHAR;

extern "C" {
__declspec(dllimport) unsigned int __cdecl wcslen(const TCHAR *Text);
__declspec(dllimport) TCHAR *__cdecl wcscpy(TCHAR *Dest, const TCHAR *Src);
__declspec(dllimport) TCHAR *__cdecl wcscat(TCHAR *Dest, const TCHAR *Src);
__declspec(dllimport) TCHAR *__cdecl wcsstr(const TCHAR *Text, const TCHAR *Find);
__declspec(dllimport) int __cdecl _wcsicmp(const TCHAR *A, const TCHAR *B);
}

inline INT appStrlen(const TCHAR *Text) { return (INT)wcslen(Text); }
inline TCHAR *appStrcpy(TCHAR *Dest, const TCHAR *Src) { return wcscpy(Dest, Src); }
inline TCHAR *appStrcat(TCHAR *Dest, const TCHAR *Src) { return wcscat(Dest, Src); }
inline TCHAR *appStrstr(const TCHAR *Text, const TCHAR *Find) { return wcsstr(Text, Find); }
inline INT appStricmp(const TCHAR *A, const TCHAR *B) { return _wcsicmp(A, B); }

#define ARRAY_COUNT(Array) (sizeof(Array) / sizeof((Array)[0]))

class FMalloc {
public:
    virtual void *Malloc(DWORD Count, const TCHAR *Tag) = 0;
    virtual void *Realloc(void *Original, DWORD Count, const TCHAR *Tag) = 0;
    virtual void Free(void *Original) = 0;
};
extern FMalloc *GMalloc;

class FArray {
public:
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
    INT Add(INT Count, INT ElementSize)
    {
        INT Index = ArrayNum;
        if ((ArrayNum += Count) > ArrayMax) {
            ArrayMax = ArrayNum + 3 * ArrayNum / 8 + 32;
            if (!Data)
                Data = GMalloc->Malloc(ArrayMax * ElementSize, L"FArray::Add");
            else
                Data = GMalloc->Realloc(Data, ArrayMax * ElementSize, L"FArray");
        }
        return Index;
    }
    INT AddCall(INT Count, INT ElementSize);
    void Remove(INT Index, INT Count, INT ElementSize);
    void Empty(INT ElementSize, INT Slack);

    void *Data;
    INT ArrayNum;
    INT ArrayMax;
};

template <class T> class TArray : public FArray {
public:
    __forceinline ~TArray() { Remove(0, ArrayNum); }
    T &operator()(INT Index) { return static_cast<T *>(Data)[Index]; }
    const T &operator()(INT Index) const { return static_cast<const T *>(Data)[Index]; }
    void Remove(INT Index, INT Count)
    {
        for (INT i = Index; i < Index + Count; i++)
            (&(*this)(i))->~T();
        FArray::Remove(Index, Count, sizeof(T));
    }
    // Retail calls the copies for the two registry lists, at 0x1f0b0 and 0x1f160.
    void Empty(INT Slack = 0);
    void EmptyInline(INT Slack = 0)
    {
        for (INT i = 0; i < ArrayNum; i++)
            (&(*this)(i))->~T();
        ArrayNum = 0;
        if (Slack) {
            if (ArrayMax != Slack) {
                ArrayMax = Slack;
                if (!Data)
                    Data = GMalloc->Malloc(sizeof(T) * Slack, L"FArray::Empty");
                else
                    Data = GMalloc->Realloc(Data, sizeof(T) * Slack, L"FArray");
            }
        } else if (Data) {
            GMalloc->Free(Data);
            Data = 0;
            ArrayMax = 0;
        }
    }
};

template <class T> inline void *operator new(unsigned int, TArray<T> &Array)
{
    INT Index = Array.FArray::Add(1, sizeof(T));
    return &Array(Index);
}

class FString : public TArray<TCHAR> {
public:
    FString() {}
    FString(const TCHAR *In);
    ~FString();
    FString &operator=(const FString &Other);
    FString &operator=(const TCHAR *Other);
    FString(const FString &Other);
    FString operator+(const TCHAR *Other) const;
    FString operator+(const FString &Other) const;
    FString Left(INT Count) const;
    FString Mid(INT Start, INT Count = 0x7fffffff) const;
    INT InStr(const TCHAR *Find, UBOOL bRight = 0) const;
    INT Len() const { return Num() ? Num() - 1 : 0; }
    const TCHAR *operator*() const { return Num() ? static_cast<const TCHAR *>(Data) : L""; }
    UBOOL Split(const FString &Separator, FString *LeftPart, FString *RightPart,
        UBOOL bRight = 0) const;
};

struct FNameEntry {
    INT Index;
    DWORD Flags;
    FNameEntry *HashNext;
    TCHAR Name[64];
};
extern TArray<FNameEntry *> FName_Names;

enum EFindName { FNAME_Find, FNAME_Add };

class FName {
public:
    FName() : Index(0) {}
    FName(const TCHAR *Name, EFindName FindType = FNAME_Add);
    const TCHAR *operator*() const { return FName_Names(Index)->Name; }
    void SetFlags(DWORD Flags) const { FName_Names(Index)->Flags |= Flags; }

    INT Index;
};

enum { RF_4000000 = 0x4000000 };

class UObject {
public:
    const TCHAR *GetPathName(UObject *StopOuter = 0, TCHAR *Buffer = 0) const;

    void *VTable;
    INT unk_4[5];
    UObject *Outer;
    DWORD ObjectFlags;
    FName Name;
    class UClass *Class;
};

class UClass : public UObject {
};
// The class at 0x10cca9c8; its name is a guess.
class UCommandlet : public UObject {
public:
    static UClass *StaticClass() { return &PrivateStaticClass; }

private:
    static UClass PrivateStaticClass;
};

// A preference page. The member names are guesses from the keys of the .int files.
struct FPreferencesInfo {
    FString Caption;
    FString ParentCaption;
    FString Class;
    FName Category;
    UBOOL Immediate;

    FPreferencesInfo() : Immediate(0) {}
};

// A class that a package registers. The member names are guesses, as above.
struct FRegistryObjectInfo {
    FString Object;
    FString Class;
    FString MetaClass;
    FString Description;
    FString Autodetect;
};

extern TArray<FPreferencesInfo> GObjPreferences;    // 0x10cc9eb0
extern TArray<FRegistryObjectInfo> GObjDrivers;     // 0x10cc9ebc

class FFileManager {
public:
    virtual void Virtual00() = 0;
    virtual void Virtual01() = 0;
    virtual void Virtual02() = 0;
    virtual void Virtual03() = 0;
    virtual void Virtual04() = 0;
    virtual void Virtual05() = 0;
    virtual void Virtual06() = 0;
    virtual void Virtual07() = 0;
    virtual void Virtual08() = 0;
    virtual void Virtual09() = 0;
    virtual void Virtual10() = 0;
    virtual void Virtual11() = 0;
    virtual TArray<FString> FindFiles(const TCHAR *Filename, UBOOL bFiles, UBOOL bDirectories) = 0;
};
extern FFileManager *GFileManager;

class FConfigCache {
public:
    virtual void Virtual00() = 0;
    virtual void Virtual01() = 0;
    virtual void Virtual02() = 0;
    virtual void Virtual03() = 0;
    virtual UBOOL GetSection(const TCHAR *Section, UBOOL bForce, TCHAR *Result, INT Size,
        const TCHAR *Filename) = 0;
};
extern FConfigCache *GConfig;

struct FPlatformInfo {
    BYTE unk_0[0x5c];
    TArray<FString> Paths;
};
extern FPlatformInfo *GPlatformInfo;

extern TCHAR GLanguage[];                           // 0x10c6f868
extern TCHAR GCachedLanguage[];                     // 0x10c925b8; the language last read

const TCHAR *appBaseDir();
INT __cdecl appSprintf(TCHAR *Dest, const TCHAR *Format, ...);
UBOOL Parse(const TCHAR *Stream, const TCHAR *Match, TCHAR *Value, INT MaxLen);
INT ExtractNumberMarker_11960(TCHAR *Text);

UBOOL Parse(const TCHAR *Stream, const TCHAR *Match, FString &Value);
UBOOL Parse(const TCHAR *Stream, const TCHAR *Match, FName &Name);
UBOOL ParseUBOOL(const TCHAR *Stream, const TCHAR *Match, UBOOL &Value);

#endif
