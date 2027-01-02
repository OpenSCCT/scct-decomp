// soldier_array_copies.cpp -- members of arrays and small structures whose only copies stand in the object of ABaseSoldier
#include "../../math/lin_interpol.h"
#include "../../object/class.h"
#include "ai_controller.h"
#include "base_soldier.h"

// A structure of 0x1a0 bytes that an array holds. Nothing else is known of it; the name is invented.
struct FRecord1a0 {
    BYTE unk_0[0x1a0];
};

typedef TArray<FSCorner> FCornerArray;
typedef TArray<FRecord1a0> FRecord1a0Array;
typedef TArray<AActor *> FActorArray;
typedef TArray<INT> FIndexArray;

// The copies of inline members that stand on their own in retail.
extern AActor *&(FActorArray::*const GLastActor)(INT) = &FActorArray::Last;
extern FSCorner &(FCornerArray::*const GCornerAt)(INT) = &FCornerArray::operator();
extern FRecord1a0 &(FRecord1a0Array::*const GRecordAt)(INT) = &FRecord1a0Array::operator();
extern void (TArrayStorage<AActor *>::*const GInsertActors)(INT, INT, INT) = &TArrayStorage<AActor *>::InsertZeroed;
extern void (FCornerArray::*const GInsertCorners)(INT, INT) = &FCornerArray::InsertZeroed;

void CopyActors(void *Place, const TArray<AActor *> &Other)
{
    new (Place) TArray<AActor *>(Other);
}

void MakeInterpolators()
{
    static FLinInterpol Interpolators[2];
    static AActor Actors[2];
}

void (FBox::*const GInitBox)() = &FBox::Init;

void MakeBox(FBox *Box)
{
    new (Box) FBox(0);
}

void EndCoverSearch(FSPollFindCover *Search)
{
    Search->~FSPollFindCover();
}
