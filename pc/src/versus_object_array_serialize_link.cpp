// versus_object_array_serialize_link.cpp -- reads or writes an array of objects, linked in as context
//
// The body follows the unit at 0xf85a0. Never a unit of its own.

#include "versus_core_objects.h"

class FArchive {
public:
    virtual ~FArchive();
    virtual void Serialize(void *Data, INT Num);
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void CountBytes(DWORD Num, DWORD Max);
    virtual FArchive &operator<<(UObject *&Object);

    INT unk_4[3];
    UBOOL ArIsLoading;
};

struct FCompactIndex {
    INT Value;
    friend FArchive &operator<<(FArchive &Ar, FCompactIndex &Index);
};

// operator<<
__declspec(noinline) FArchive &operator<<(FArchive &Ar, TArray<UObject *> &Objects)
{
    Ar.CountBytes(Objects.ArrayNum * sizeof(UObject *), Objects.ArrayMax * sizeof(UObject *));
    if (Ar.ArIsLoading) {
        INT NewNum;
        Ar << *(FCompactIndex *)&NewNum;
        Objects.Empty(NewNum);
        for (INT i = 0; i < NewNum; i++)
            Ar << Objects(Objects.Add());
    } else {
        Ar << *(FCompactIndex *)&Objects.ArrayNum;
        for (INT i = 0; i < Objects.ArrayNum; i++)
            Ar << Objects(i);
    }
    return Ar;
}

// Another caller, as retail has.
void Driver_ObjectArrays(FArchive &Ar, TArray<UObject *> *Objects)
{
    Ar << Objects[0] << Objects[1];
}
