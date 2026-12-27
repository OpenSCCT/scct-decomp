// w3_item_0387.cpp -- AActor::SetZone and ALevelInfo::SetZone (Versus)

#include "../build.h"
#include "../../unreal_types.h"
#include "../core/integer_types.h"
#include "../core/unknown.h"
#include "../core/name.h"
#include "../math/core_math.h"
#include "../object/object.h"
#include "../core/containers.h"
#include "actor_types.h"
#include "../core/qword.h"
#include "info.h"
#include "../script/frame.h"

#define INDEX_NONE (-1)

struct FGuid;
struct FFrame;
class UFunction;
class UClass;
class ULevel;
class UModel;

// UObject::IsProbing
inline UBOOL UObject::IsProbing(FName ProbeName) const
{
    return ProbeName.GetIndex() < NAME_ProbeFirst
        || ProbeName.GetIndex() >= NAME_ProbeEnd
        || !StateFrame
        || (StateFrame->ProbeMask & ((QWORD)1 << (ProbeName.GetIndex() - NAME_ProbeFirst)));
}

struct FBspNode {
    FPlane Plane;
    BYTE   unk_10[0x20];
    INT    iChild[2];
    BYTE   unk_38[0x14];
    SWORD  iLeaf[2];
    BYTE   unk_50[0x8];
    BYTE   iZone[2];
    BYTE   NumVertices;
    BYTE   NodeFlags;
};

struct FZoneProperties {
    AZoneInfo *ZoneActor;
    BYTE       unk_04[0xc];
};

class UModel : public UObject {
public:
    BYTE                    unk_28[0x2c];
    TArray<FBspNode>        Nodes;
    BYTE                    unk_60[0xa4];
    INT                     RootOutside;
    BYTE                    unk_108[0xc];
    TArray<FZoneProperties> Zones;

    AZoneInfo *GetZoneActor(INT iZone) const
    {
        return iZone < Zones.Num() ? Zones(iZone).ZoneActor : 0;
    }
    FPointRegion PointRegion(AZoneInfo *Zone, const FVector &Location) const;
};

class ULevel : public UObject {
public:
    BYTE    unk_28[0x114];
    UModel *Model;
};

// AActor::SetZone -- updates the actor's BSP zone region and fires zone transition events.
void AActor::SetZone(UBOOL bTest, UBOOL bForceRefresh)
{
    if (bDeleteMe)
        return;

    if (bForceRefresh)
        Region = FPointRegion(Level);

    FPointRegion NewRegion = GetLevel()->Model->PointRegion(Level, Location);
    if (NewRegion.Zone != Region.Zone) {
        if (!bTest) {
            Region.Zone->eventActorLeaving(this);
            eventZoneChange(NewRegion.Zone);
        }
        Region = NewRegion;
        if (!bTest)
            Region.Zone->eventActorEntered(this);
    } else {
        Region = NewRegion;
    }
}

// ALevelInfo::SetZone -- keeps LevelInfo's region bound to itself.
void ALevelInfo::SetZone(UBOOL bTest, UBOOL bForceRefresh)
{
    if (bDeleteMe)
        return;

    Region = FPointRegion(Level);
}

// AZoneInfo::eventActorEntered (0x11da40) -- script event dispatched when an actor enters a zone.
void AZoneInfo::eventActorEntered(AActor *Other)
{
    struct { AActor *Other; } Parms;
    if (IsProbing(NAME_ActorEntered)) {
        Parms.Other = Other;
        ProcessEvent(FindFunctionChecked(NAME_ActorEntered), &Parms);
    }
}

// AActor::eventZoneChange (0x11da90) -- script event dispatched when an actor changes zones.
void AActor::eventZoneChange(AZoneInfo *NewZone)
{
    struct { AZoneInfo *NewZone; } Parms;
    if (IsProbing(NAME_ZoneChange)) {
        Parms.NewZone = NewZone;
        ProcessEvent(FindFunctionChecked(NAME_ZoneChange), &Parms);
    }
}

// AZoneInfo::eventActorLeaving (0x11dae0) -- script event dispatched when an actor leaves a zone.
void AZoneInfo::eventActorLeaving(AActor *Other)
{
    struct { AActor *Other; } Parms;
    if (IsProbing(NAME_ActorLeaving)) {
        Parms.Other = Other;
        ProcessEvent(FindFunctionChecked(NAME_ActorLeaving), &Parms);
    }
}

// UModel::PointRegion (0x143370) -- finds the BSP leaf and zone containing Location.
FPointRegion UModel::PointRegion(AZoneInfo *Zone, const FVector &Location) const
{
    if (!Nodes.Num())
        return FPointRegion(Zone);

    INT iNode = 0;
    INT Outside = RootOutside;
    INT iPrevNode;
    INT IsFront;
    do {
        const FBspNode &Node = Nodes(iNode);
        IsFront = Node.Plane.PlaneDot(Location) >= 0.0f;
        if (IsFront)
            Outside = Outside || (Node.NumVertices > 0 && !(Node.NodeFlags & 0x21));
        else
            Outside = Outside && (Node.NumVertices == 0 || (Node.NodeFlags & 0x21));
        iPrevNode = iNode;
        iNode = Node.iChild[IsFront];
    } while (iNode != INDEX_NONE);

    const FBspNode &PrevNode = Nodes(iPrevNode);
    INT iLeaf = PrevNode.iLeaf[IsFront];
    BYTE ZoneNumber = Zones.Num() ? PrevNode.iZone[IsFront] : 0;
    AZoneInfo *ResultZone = GetZoneActor(ZoneNumber) ? GetZoneActor(ZoneNumber) : Zone;
    return FPointRegion(ResultZone, iLeaf, ZoneNumber);
}

// Scaffolding for the LTCG link, not part of the unit.
void Escape(void *);
#pragma inline_depth(0)
void Keep_SetZone(AActor *Object, UBOOL bTest, UBOOL bForceRefresh)
{
    Object->AActor::SetZone(bTest, bForceRefresh);
}
#pragma inline_depth()

void Driver_11d700(AActor *A, AZoneInfo *Z, UModel *M, const FVector &V)
{
    Escape((void *)&Keep_SetZone);
    A->eventZoneChange(Z);
    Z->eventActorEntered(A);
    Z->eventActorLeaving(A);
    FPointRegion R = M->PointRegion(Z, V);
    Escape(&R);
}
