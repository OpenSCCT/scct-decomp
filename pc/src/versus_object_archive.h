// versus_object_archive.h -- the archive as the object system's own archives extend it
#ifndef VERSUS_OBJECT_ARCHIVE_H
#define VERSUS_OBJECT_ARCHIVE_H

#include "versus_core_objects.h"

// The archive. The constructor and the slots follow the retail archives at 0x1b7f0-0x1da30.
class FArchive {
public:
    FArchive()
        : ArVer(175), ArNetVer(2000), ArLicenseeVer(0), ArIsLoading(0), ArIsSaving(0),
          ArIsTrans(0), ArIsPersistent(0), ArForEdit(1), ArForClient(1), ArForServer(1),
          ArIsError(0), ArIsCriticalError(0), unk_34(3), unk_38(0), ArMaxSerializeSize(-1)
    {
    }
    virtual ~FArchive() {}
    virtual void Serialize(void *Data, INT Num);
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void CountBytes(DWORD Num, DWORD Max);
    virtual FArchive &operator<<(UObject *&Object);
    virtual FArchive &operator<<(FName &Name);
    virtual INT MapName(FName *Name);
    virtual INT MapObject(UObject *Object);
    virtual INT Tell();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void Seek(INT Pos);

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
    INT ArMaxSerializeSize;
};

#endif // VERSUS_OBJECT_ARCHIVE_H
