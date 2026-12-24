// archive.h -- FArchive, the reader, writer and counter behind every Serialize function
#ifndef CAMPAIGN_CORE_ARCHIVE_H
#define CAMPAIGN_CORE_ARCHIVE_H

#include "../../unreal_types.h"

class FLazyLoader;
class UObject;
struct FName;

// The version numbers that a new archive takes over. The names are invented.
INT GetPackageVersion();                // 0x3ca040: 124
INT GetPackageVersion2();               // 0x3ca050: 0
INT GetPackageVersion3();               // 0x3ca060: 0

// An INT that is saved in one to five bytes, six bits first and then seven at a time.
struct FCompactIndex {
    INT Value;
};

// 0x3c bytes. The virtual functions are in the order of the base class's table at 0x110b7e68. The names
// AtLimit, SetLimit and Limit are invented from what the code does with them.
class FArchive {
public:
    // 0x9b30
    FArchive()
        : ArVer(100), ArNetVer(600), ArIsLoading(0), ArIsSaving(0), ArIsTrans(0), ArIsPersistent(0), ArForEdit(1),
          ArForClient(1), ArForServer(1), ArIsError(0), Limit(-1)
    {
        PackageVer = GetPackageVersion();
        PackageVer2 = GetPackageVersion2();
        PackageVer3 = GetPackageVersion3();
    }
    virtual ~FArchive() {}
    virtual void Serialize(void *Data, INT Num);
    virtual void SerializeBits(void *Data, INT NumBits);
    virtual void SerializeInt(DWORD &Value, DWORD Max);
    virtual void Preload(UObject *Object);
    virtual void CountBytes(DWORD Num, DWORD Max);
    // The compiler lays overloads out in reverse: slot 6 takes the object, slot 7 the name.
    virtual FArchive &operator<<(FName &Name);
    virtual FArchive &operator<<(UObject *&Object);
    virtual INT MapName(FName *Name);
    virtual INT MapObject(UObject *Object);
    virtual INT Tell();
    virtual INT TotalSize();
    virtual UBOOL AtEnd();
    virtual UBOOL AtLimit();
    virtual void SetLimit(INT Position);
    virtual void Seek(INT Position);
    virtual void AttachLazyLoader(FLazyLoader *LazyLoader);
    virtual void DetachLazyLoader(FLazyLoader *LazyLoader);
    virtual void VirtualSlot18(INT);    // empty here; its parameter is not identified
    virtual void Precache(INT HintCount);
    virtual void Flush();
    virtual UBOOL Close();
    virtual UBOOL GetError();

    FArchive &ByteOrderSerialize(void *Data, INT Num)
    {
        Serialize(Data, Num);
        return *this;
    }

    INT Ver() const { return ArVer; }
    INT NetVer() const { return ArNetVer; }
    INT GetPackageVer() const { return PackageVer; }        // the name is invented
    UBOOL IsLoading() const { return ArIsLoading; }
    UBOOL IsSaving() const { return ArIsSaving; }
    UBOOL IsTrans() const { return ArIsTrans; }
    UBOOL IsPersistent() const { return ArIsPersistent; }
    UBOOL IsError() const { return ArIsError; }

    friend FArchive &operator<<(FArchive &Ar, BYTE &Value)
    {
        Ar.Serialize(&Value, sizeof(Value));
        return Ar;
    }
    friend FArchive &operator<<(FArchive &Ar, _WORD &Value)
    {
        Ar.Serialize(&Value, sizeof(Value));
        return Ar;
    }
    friend FArchive &operator<<(FArchive &Ar, INT &Value)
    {
        Ar.Serialize(&Value, sizeof(Value));
        return Ar;
    }
    friend FArchive &operator<<(FArchive &Ar, DWORD &Value)
    {
        Ar.Serialize(&Value, sizeof(Value));
        return Ar;
    }
    friend FArchive &operator<<(FArchive &Ar, short &Value)
    {
        Ar.Serialize(&Value, sizeof(Value));
        return Ar;
    }
    friend FArchive &operator<<(FArchive &Ar, unsigned __int64 &Value)
    {
        Ar.Serialize(&Value, sizeof(Value));
        return Ar;
    }
    friend FArchive &operator<<(FArchive &Ar, FLOAT &Value)
    {
        Ar.Serialize(&Value, sizeof(Value));
        return Ar;
    }
    friend FArchive &operator<<(FArchive &Ar, FCompactIndex &Index);

    INT ArVer;
    INT ArNetVer;
    INT PackageVer;     // these three are invented names
    INT PackageVer2;
    INT PackageVer3;
    UBOOL ArIsLoading;
    UBOOL ArIsSaving;
    UBOOL ArIsTrans;
    UBOOL ArIsPersistent;
    UBOOL ArForEdit;
    UBOOL ArForClient;
    UBOOL ArForServer;
    UBOOL ArIsError;
    INT Limit;          // the position that reading must not pass, or -1
};

#endif // CAMPAIGN_CORE_ARCHIVE_H
