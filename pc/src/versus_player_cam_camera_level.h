// versus_player_cam_camera_level.h -- what ASPlayerCam::UpdateCamera asks of the level
#ifndef VERSUS_PLAYER_CAM_CAMERA_LEVEL_H
#define VERSUS_PLAYER_CAM_CAMERA_LEVEL_H

#include "versus_player_cam_layout.h"

template<class T> inline T Clamp(const T X, const T Min, const T Max)
{
    return X < Min ? Min : X < Max ? X : Max;
}

FLOAT FInterpConstantTo(FLOAT Current, FLOAT Target, FLOAT DeltaTime, FLOAT Speed);

enum { TRACE_Pawns = 1 };      // name invented

struct FIteratorList {
    FIteratorList *Next;

    FIteratorList() {}
    FIteratorList(FIteratorList *InNext) : Next(InNext) {}
};

struct FIteratorActorList : public FIteratorList {
    AActor *Actor;

    FIteratorActorList() {}
    FIteratorActorList(FIteratorActorList *InNext, AActor *InActor)
        : FIteratorList(InNext), Actor(InActor)
    {}
};

// What a move or a trace hit.
struct FCheckResult : public FIteratorActorList {
    FVector           Location;
    FVector           Normal;
    class UPrimitive *Primitive;
    FLOAT             Time;
    INT               Item;
    UMaterial        *Material;
    INT               unk_30;
    INT               unk_34;

    FCheckResult() : Material(0), unk_30(0), unk_34(0) {}
    FCheckResult(FLOAT InTime, FCheckResult *InNext = 0);
    FCheckResult *GetNext() const { return (FCheckResult *)Next; }
};

class ULevel : public UObject {
public:
    BYTE             unk_28[0x2c - 0x28];
    TArray<AActor *> Actors;
    BYTE             unk_38[0x5c - 0x38];
    TArray<AActor *> BoneActors;        // name invented

    UBOOL SingleLineCheck(FCheckResult &Hit, AActor *SourceActor, const FVector &End,
                          const FVector &Start, DWORD TraceFlags,
                          const FVector &Extent = GMath_Zero);
    UBOOL FarMoveActor(AActor *Actor, const FVector &Destination, UBOOL bTest, UBOOL bNoCheck,
                       UBOOL bUnknown);
    UBOOL MoveActor(AActor *Actor, const FVector &Delta, const FRotator &NewRotation,
                    FCheckResult &Hit, UBOOL bTest, UBOOL bIgnorePawns, UBOOL bIgnoreBases,
                    UBOOL bNoFail, UBOOL bUnknown);
};

#endif // VERSUS_PLAYER_CAM_CAMERA_LEVEL_H
