// versus_core_archive.h -- FArchive, the reader, writer and counter behind every Serialize function
#ifndef VERSUS_CORE_ARCHIVE_H
#define VERSUS_CORE_ARCHIVE_H

#include "versus_build.h"
#include "unreal_types.h"

class FName;
class FLazyLoader;
class UObject;

// An INT that is saved in one to five bytes, six bits first and then seven at a time.
struct FCompactIndex {
    INT Value;
};

// 0x40 bytes. The virtual functions are in the order of the base class's table at 0x10c0e918. The
// names AtLimit, SetLimit, Limit and MaxTextLength are invented from what the code does with them.
class FArchive {
public:
    FArchive()
        : ArVer(175), ArNetVer(2000), ArLicenseeVer(0), ArIsLoading(0), ArIsSaving(0), ArIsTrans(0),
          ArIsPersistent(0), ArForEdit(1), ArForClient(1), ArForServer(1), ArIsError(0),
          ArIsCriticalError(0), unk_34(3), MaxTextLength(0), Limit(-1)
    {
    }
    // Retail calls the copy constructor at 0xe0020 from two writers and never inlines it. Assigning
    // a writer copies none of these members.
    FArchive(const FArchive &Other);
    FArchive &operator=(const FArchive &) { return *this; }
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
    virtual void Precache(INT HintCount);
    virtual void Flush();
    virtual UBOOL Close();
    virtual UBOOL GetError();
    virtual INT VirtualSlot22();    // 0, or the position in the compressed archives

    FArchive &ByteOrderSerialize(void *Data, INT Num)
    {
        Serialize(Data, Num);
        return *this;
    }

    INT Ver() const { return ArVer; }
    INT NetVer() const { return ArNetVer; }
    INT LicenseeVer() const { return ArLicenseeVer; }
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
    INT ArLicenseeVer;
    UBOOL ArIsLoading;
    UBOOL ArIsSaving;
    UBOOL ArIsTrans;
    UBOOL ArIsPersistent;
    UBOOL ArForEdit;
    UBOOL ArForClient;
    UBOOL ArForServer;
    UBOOL ArIsError;
    UBOOL ArIsCriticalError;
    INT unk_34;
    INT MaxTextLength;  // reading a longer FString is an error, unless this is 0
    INT Limit;          // the position that reading must not pass, or -1
};

#endif // VERSUS_CORE_ARCHIVE_H
