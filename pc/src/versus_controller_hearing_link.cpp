// versus_controller_hearing_link.cpp -- callees of AController::CanHearSound, linked in as context
//
// ULevel::CheckSoundOcclusion (0xf8240) and UModel::PointRegion (0x143370) have the recorded units'
// bodies. UModel::FastLineCheck (0x141ef0) is written from its bytes.
extern "C" double __cdecl pow(double Base, double Power);
#include "versus_controller_hearing.h"

struct FCheckResult {
    BYTE Data[0x38];
};

extern const FVector *GMath_Zero;
extern UModel *GLineCheckModelNodes;        // name invented
UBOOL LineCheckNodes(INT iNode, FVector End, const FVector &Start, UBOOL Outside);

__declspec(noinline) BYTE UModel::FastLineCheck(const FVector &End, const FVector &Start)
{
    GLineCheckModelNodes = (UModel *)Nodes.Data;
    if (Nodes.ArrayNum)
        return (BYTE)LineCheckNodes(0, End, Start, RootOutside);
    return (BYTE)RootOutside;
}

__declspec(noinline) UBOOL ULevel::CheckSoundOcclusion(INT Occlusion, const FVector &End,
                                                       const FVector &Start, AActor *SoundMaker)
{
    FCheckResult Hit;
    switch (Occlusion) {
    case 0:
    case 2:
        return Model->FastLineCheck(End, Start);
    case 3:
        return SingleLineCheck(Hit, SoundMaker, End, Start, 0x286, *GMath_Zero);
    }
    return 1;
}

__declspec(noinline) FPointRegion UModel::PointRegion(AZoneInfo *Zone,
                                                      const FVector &Location) const
{
    FPointRegion Result(Zone);
    if (Nodes.Num()) {
        INT iNode = 0;
        INT iPrevNode = 0;
        INT IsFront = 0;
        UBOOL Outside = RootOutside;
        while (iNode != INDEX_NONE) {
            const FBspNode &Node = Nodes(iNode);
            IsFront = Node.Plane.PlaneDot(Location) >= 0.f;
            Outside = IsFront ? (Outside || Node.IsCsg()) : (Outside && !Node.IsCsg());
            iPrevNode = iNode;
            iNode = Node.iChild[IsFront];
        }
        Result.iLeaf = Nodes(iPrevNode).iLeaf[IsFront];
        Result.ZoneNumber = Zones.Num() ? Nodes(iPrevNode).iZone[IsFront] : 0;
        Result.Zone = GetZoneActor(Result.ZoneNumber) ? GetZoneActor(Result.ZoneNumber) : Zone;
    }
    return Result;
}
