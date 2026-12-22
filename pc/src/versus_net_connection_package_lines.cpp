// versus_net_connection_package_lines.cpp -- the lines that tell the other end which packages to use
#include "versus_build.h"
#include "unreal_types.h"

typedef unsigned int UINT;

extern "C" __declspec(dllimport) TCHAR *__cdecl wcsstr(const TCHAR *Text, const TCHAR *Find);
INT appSprintf(TCHAR *Dest, const TCHAR *Format, ...);

inline TCHAR *appStrstr(const TCHAR *Text, const TCHAR *Find) { return wcsstr(Text, Find); }

class FMalloc {
public:
    virtual void *Malloc(DWORD Count, const TCHAR *Tag);
    virtual void *Realloc(void *Original, DWORD Count, const TCHAR *Tag);
    virtual void Free(void *Original);
};
extern FMalloc *GMalloc;

class FArray {
public:
    ~FArray()
    {
        if (Data) {
            GMalloc->Free(Data);
            Data = 0;
        }
        ArrayNum = ArrayMax = 0;
    }
    INT Num() const { return ArrayNum; }
    void Remove(INT Index, INT Count, INT ElementSize);

    void *Data;
    INT ArrayNum;
    INT ArrayMax;
};

template <class T> class TArray : public FArray {
public:
    ~TArray() { Remove(0, ArrayNum); }

    T &operator()(INT Index) { return ((T *)Data)[Index]; }
    const T &operator()(INT Index) const { return ((T *)Data)[Index]; }
    void Remove(INT Index, INT Count)
    {
        for (INT i = Index; i < Index + Count; i++)
            (&(*this)(i))->~T();
        FArray::Remove(Index, Count, sizeof(T));
    }
    void Empty()
    {
        ArrayNum = 0;
        if (Data) {
            GMalloc->Free(Data);
            Data = 0;
            ArrayMax = 0;
        }
    }
};

// A loop over the items of an array.
template <class T> class TArrayIterator {
public:
    TArrayIterator(TArray<T> &InArray) : Array(InArray), Index(0) {}
    void operator++() { ++Index; }
    operator UBOOL() const { return Index < Array.Num(); }
    T *operator->() const { return &Array(Index); }

private:
    TArray<T> &Array;
    INT Index;
};

class FString : public TArray<TCHAR> {
public:
    FString(const TCHAR *Text);
    ~FString() { Empty(); }
    FString &operator=(const FString &Other);
    const TCHAR *operator*() const { return Num() ? (const TCHAR *)Data : L""; }
    INT InStr(const TCHAR *Find) const
    {
        const TCHAR *Found = appStrstr(**this, Find);
        return Found ? Found - **this : -1;
    }
    FString Mid(INT Start, INT Count = 0x7fffffff) const;
};

struct FNameEntry {
    INT Index;
    DWORD Flags;
    FNameEntry *HashNext;
    TCHAR Name[64];
};

class FName {
public:
    const TCHAR *operator*() const { return Names(Index)->Name; }
    INT GetIndex() const { return Index; }

    static TArray<FNameEntry *> Names;
    INT Index;
};

enum EName { NAME_None = 0 };

class FOutputDevice {
public:
    virtual void Serialize(const TCHAR *Text, EName Event) = 0;
    void __cdecl Logf(const TCHAR *Format, ...);
};

struct FGuid {
    TCHAR *String(TCHAR *Buffer) const
    {
        appSprintf(Buffer, L"%08X%08X%08X%08X", A, B, C, D);
        return Buffer;
    }

    DWORD A, B, C, D;
};

class UObject {
public:
    virtual void VirtualSlot0();

    FName GetFName() const { return Name; }
    const TCHAR *GetName() const { return *Name; }

    BYTE unk_4[0x20 - 0x4];
    FName Name;
    class UClass *Class;
};

// One package both ends agreed on: 0x44 bytes.
struct FPackageInfo {
    FString URL;
    UObject *Linker;                // +0x0c
    UObject *Parent;
    FGuid Guid;                     // +0x14
    INT FileSize;                   // +0x24
    BYTE unk_28[0x38 - 0x28];
    INT LocalGeneration;            // +0x38
    INT RemoteGeneration;
    DWORD PackageFlags;             // +0x40
};

class UPackageMap : public UObject {
public:
    TArray<FPackageInfo> List;      // +0x28
};

class UPlayer : public UObject, public FOutputDevice {
public:
    BYTE unk_2c[0xb4 - 0x2c];
};

class UNetConnection : public UPlayer {
public:
    void SendPackageMap();

    UPackageMap *PackageMap;        // +0xb4
};

// UNetConnection::SendPackageMap
void UNetConnection::SendPackageMap()
{
    for (TArrayIterator<FPackageInfo> It(PackageMap->List); It; ++It) {
        FString Name(*It->URL);
        INT Pos;
        while ((Pos = Name.InStr(L"\\")) != -1)
            Name = Name.Mid(Pos + 1);
        while ((Pos = Name.InStr(L":")) != -1)
            Name = Name.Mid(Pos + 1);
        while ((Pos = Name.InStr(L"/")) != -1)
            Name = Name.Mid(Pos + 1);
        while ((Pos = Name.InStr(L"\\")) != -1)
            Name = Name.Mid(Pos + 1);
        TCHAR Guid[40];
        It->Guid.String(Guid);
        Logf(L"USES GUID=%s PKG=%s\xa7(%i) FLAGS=%i SIZE=%i GEN=%i FNAME=%s", Guid,
             It->Parent->GetName(), It->Parent->GetFName().GetIndex(), It->PackageFlags,
             It->FileSize, It->LocalGeneration, *Name);
    }
}

// Scaffolding for the link, not part of the unit.
void Driver_SendPackageMap(UNetConnection *First, UNetConnection *Second)
{
    First->SendPackageMap();
    Second->SendPackageMap();
}
