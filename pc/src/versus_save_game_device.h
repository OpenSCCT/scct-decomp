// versus_save_game_device.h -- the profile files of the PC save game device
//
// Offsets and vtable slots come from the retail code at 0xe5dc0-0xe6300 and 0x20e800-0x20f000.
// The operation numbers are those the script natives of the menus queue.
#ifndef VERSUS_SAVE_GAME_DEVICE_H
#define VERSUS_SAVE_GAME_DEVICE_H

typedef int INT;
typedef unsigned long DWORD;
typedef DWORD UBOOL;
typedef unsigned char BYTE;
typedef unsigned short TCHAR;
typedef float FLOAT;

extern "C" {
__declspec(dllimport) unsigned int __cdecl wcslen(const TCHAR *Text);
__declspec(dllimport) TCHAR *__cdecl wcscpy(TCHAR *Dest, const TCHAR *Src);
__declspec(dllimport) TCHAR *__cdecl wcscat(TCHAR *Dest, const TCHAR *Src);
__declspec(dllimport) TCHAR *__cdecl wcsstr(const TCHAR *Text, const TCHAR *Find);
__declspec(dllimport) TCHAR *__cdecl wcschr(const TCHAR *Text, TCHAR Find);
__declspec(dllimport) int __cdecl wcscmp(const TCHAR *A, const TCHAR *B);
__declspec(dllimport) int __cdecl _wcsicmp(const TCHAR *A, const TCHAR *B);
}
INT __cdecl appSprintf(TCHAR *Dest, const TCHAR *Format, ...);

class FMalloc {
public:
    virtual void *Malloc(DWORD Count, const TCHAR *Tag) = 0;
    virtual void *Realloc(void *Original, DWORD Count, const TCHAR *Tag) = 0;
    virtual void Free(void *Original) = 0;
};
extern FMalloc *GMalloc;

extern const TCHAR FArrayAddTag[];      // L"FArray::Add"
extern const TCHAR FArrayTag[];         // L"FArray"

class FArray {
public:
    FArray() : Data(0), ArrayNum(0), ArrayMax(0) {}

    INT Num() const { return ArrayNum; }
    INT Add(INT Count, INT ElementSize)
    {
        INT Index = ArrayNum;
        if ((ArrayNum += Count) > ArrayMax) {
            ArrayMax = ArrayNum + 3 * ArrayNum / 8 + 32;
            Realloc(ElementSize);
        }
        return Index;
    }
    void Realloc(INT ElementSize)
    {
        Data = !Data ? GMalloc->Malloc(ArrayMax * ElementSize, FArrayAddTag)
                     : GMalloc->Realloc(Data, ArrayMax * ElementSize, FArrayTag);
    }
    void Empty(INT ElementSize, INT Slack);
    void Remove(INT Index, INT Count, INT ElementSize);

    void *Data;
    INT ArrayNum;
    INT ArrayMax;
};

template <class T> class TArray : public FArray {
public:
    TArray() {}
    ~TArray();

    T &operator()(INT Index) { return static_cast<T *>(Data)[Index]; }
    void Empty(INT Slack = 0);
    void Remove(INT Index, INT Count = 1)
    {
        for (INT i = Index; i < Index + Count; i++)
            (&(*this)(i))->~T();
        FArray::Remove(Index, Count, sizeof(T));
    }
};

template <class T> __declspec(noinline) void TArray<T>::Empty(INT Slack)
{
    for (INT i = 0; i < ArrayNum; i++)
        (&(*this)(i))->~T();
    FArray::Empty(sizeof(T), Slack);
}

template <class T> inline void *operator new(unsigned int Size, TArray<T> &Array)
{
    INT Index = Array.FArray::Add(1, sizeof(T));
    return &Array(Index);
}

class FString : public FArray {
public:
    FString() {}
    FString(const TCHAR *In);
    ~FString();
    FString &operator=(const FString &Other);
    FString &operator+=(const TCHAR *Str);

    const TCHAR *operator*() const { return Num() ? static_cast<const TCHAR *>(Data) : L""; }
};

class FFileManager {
public:
    virtual void Virtual00() = 0;
    virtual void Virtual01() = 0;
    virtual void Virtual02() = 0;
    virtual void Virtual03() = 0;
    virtual void Virtual04() = 0;
    virtual UBOOL Delete(const TCHAR *Filename, UBOOL bRequireExists, UBOOL bEvenReadOnly) = 0;
    virtual void Virtual06() = 0;
    virtual void Virtual07() = 0;
    virtual void Virtual08() = 0;
    virtual void Virtual09() = 0;
    virtual void Virtual10() = 0;
    virtual void Virtual11() = 0;
    virtual TArray<FString> FindFiles(const TCHAR *Filename, UBOOL bFiles, UBOOL bDirs) = 0;
};
extern FFileManager *GFileManager;

struct FPlatformInfo {
    INT unk_0[13];
    FString unk_34;
};
extern FPlatformInfo *GPlatformInfo;

class UClass;

enum {
    ObjectFlag_00800000 = 0x00800000,   // ConditionalDestroy has run for this object
    ObjectFlag_80000000 = 0x80000000    // cleared when ConditionalDestroy runs
};

class UObject {
public:
    virtual ~UObject();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Destroy();
    virtual void Virtual10();
    virtual void Virtual11();
    virtual void Virtual12();
    virtual void Virtual13();
    virtual void Virtual14();
    virtual void Virtual15();
    virtual void Virtual16();
    virtual void Virtual17();
    virtual void Virtual18();
    virtual void Virtual19();
    virtual void Virtual20();
    virtual void Virtual21();

    UClass *GetClass() const { return Class; }
    void ConditionalDestroy()
    {
        if (Index != -1 && !(ObjectFlags & ObjectFlag_00800000)) {
            ObjectFlags &= ~ObjectFlag_80000000;
            ObjectFlags |= ObjectFlag_00800000;
            Destroy();
        }
    }
    void LoadConfig(UBOOL bPropagate, UClass *Class, const TCHAR *Filename);
    void __stdcall SaveConfig(DWORD Flags, const TCHAR *Filename, UBOOL bSaveDefaults);

    INT Index;
    INT unk_8[5];
    DWORD ObjectFlags;
    INT Name;
    UClass *Class;
};

class USubsystem : public UObject {
public:
    USubsystem() {}
    virtual ~USubsystem();
    virtual void Tick(FLOAT DeltaTime);
};

class FExec {
public:
    virtual UBOOL Exec(const TCHAR *Command, void *Ar) = 0;
};

enum EProfileOperation {
    PROFILE_GetList = 1,
    PROFILE_Write = 2,
    PROFILE_Remove = 3,
    PROFILE_GetAccountList = 4,
    PROFILE_WriteAccountList = 5,
    PROFILE_Use = 6,
    PROFILE_MAX = 7
};

class USaveGameDevice : public USubsystem, public FExec {
public:
    USaveGameDevice() { unk_30 = 0; }
    virtual ~USaveGameDevice();
    virtual void Virtual23();
    virtual void Virtual24();
    virtual void Virtual25();
    virtual void Virtual26();
    virtual void Virtual27();
    virtual void StartNextOperation();
    virtual UBOOL Exec(const TCHAR *Command, void *Ar);

    INT CurrentOperation() const { return Depth ? Operations[0] : 0; }
    void FinishOperation(INT Operation);    // RVA 0xe5dc0

    UObject *Profile;
    INT unk_30;
    UBOOL Done[PROFILE_MAX];
    INT Progress;
    FString ProfileName;
    FString unk_60;
    INT unk_6c[2];
    TArray<FString> Profiles;
    FString Text;
    INT unk_8c[3];
    INT Status[PROFILE_MAX];
    INT Operations[16];
    INT Parameters[16];
    INT Depth;
};

class UPCSaveGameDevice : public USaveGameDevice {
public:
    UPCSaveGameDevice();
    virtual ~UPCSaveGameDevice();
    virtual void Tick(FLOAT DeltaTime);
    virtual void StartNextOperation();
    virtual UBOOL Exec(const TCHAR *Command, void *Ar);

    void UseProfile();
    void WriteProfile();
    void RemoveProfile();
    void GetProfileList();

    FString LogFile;
};
extern UPCSaveGameDevice *GPCSaveGameDevice;

#endif
