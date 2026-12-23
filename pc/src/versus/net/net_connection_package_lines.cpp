// net_connection_package_lines.cpp -- the lines that tell the other end which packages to use
#include "../build.h"
#include "../../unreal_types.h"
#include "../core/memory_allocator.h"
#include "../core/guid_text.h"
#include "../core/name.h"
#include "../core/containers.h"
#include "../core/array_free.h"
#include "../core/array_destroy.h"
#include "../core/array_remove.h"
#include "../core/array_empty_all.h"
#include "../core/string_free.h"
#include "../core/string_empty.h"

typedef unsigned int UINT;

extern "C" __declspec(dllimport) TCHAR *__cdecl wcsstr(const TCHAR *Text, const TCHAR *Find);
INT __cdecl appSprintf(TCHAR *Dest, const TCHAR *Format, ...);

inline TCHAR *appStrstr(const TCHAR *Text, const TCHAR *Find) { return wcsstr(Text, Find); }

#include "../core/name_table.h"
#include "../core/output_device.h"
#include "../object/object.h"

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
