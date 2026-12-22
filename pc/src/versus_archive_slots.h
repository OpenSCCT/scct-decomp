// versus_archive_slots.h -- the archive interface with every virtual function in vtable order
//
// The slots are those of the base class's vtable at 0x10c0e918. The names of slots 13 and 14, and
// that of the member they use, are invented from the comparison and the store they make.
#ifndef VERSUS_ARCHIVE_SLOTS_H
#define VERSUS_ARCHIVE_SLOTS_H

class FArchive {
public:
    virtual ~FArchive();
    virtual void Serialize(void *Data, INT Num);
    virtual void SerializeBits(void *Data, INT NumBits);
    virtual void SerializeInt(DWORD &Value, DWORD Max);
    virtual void Preload(UObject *Object);
    virtual void CountBytes(DWORD Num, DWORD Max);
    // The compiler lays the overloads out in reverse: slot 6 takes the object, slot 7 the name.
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
    virtual void AttachLazyLoader(class FLazyLoader *LazyLoader);
    virtual void DetachLazyLoader(class FLazyLoader *LazyLoader);
    virtual void Precache(INT HintCount);
    virtual void Flush();
    virtual UBOOL Close();
    virtual UBOOL GetError();
    virtual void VirtualSlot22();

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
    INT unk_38;
    INT Limit;
};

#endif // VERSUS_ARCHIVE_SLOTS_H
