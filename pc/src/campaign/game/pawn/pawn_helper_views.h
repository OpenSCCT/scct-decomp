// pawn_helper_views.h -- helper classes that AEPawn uses and that no other header declares
#ifndef CAMPAIGN_GAME_PAWN_PAWN_HELPER_VIEWS_H
#define CAMPAIGN_GAME_PAWN_PAWN_HELPER_VIEWS_H

#include "../../math/core_math.h"

class AActor;
class ANavigationPoint;
class APawn;
class USound;

// A direction in a cube around the origin. The name is that of the function at 0x11c640 with the same job.
FVector VRand();                                                                // 0x18a5b0

// Up to 32 places, sorted by their distance. The names are invented.
struct FSortedPathList {
    ANavigationPoint *Path[32];
    INT Dist[32];
    INT numPoints;

    FSortedPathList() { numPoints = 0; }
    void AddPath(ANavigationPoint *Place, INT Distance);                        // 0x1c49c0
    ANavigationPoint *FindVisible(APawn *Searcher);                             // 0x1c4c00
    ANavigationPoint *FindAnchor(APawn *Searcher, INT Option, FVector Place, INT Option2);   // 0x1c4db0
};

// What moves the mouth of a pawn to a sound: 0x20 bytes. The names are invented.
class CLipSynchData {
public:
    CLipSynchData(USound *Sound, AActor *Actor, INT Channel);                   // 0x1ceb30
    void Start();                                                               // 0x1ce240

    INT unk_0[8];
};

// VIEW: part of ANavMeshActor and of UENavMesh, which point at each other. The name of Owner is invented.
struct FNavMeshActorPart {
    BYTE unk_0[0x34c];
    class UENavMesh *NavMesh;           // 0x34c
};
struct FNavMeshOwnerPart {
    BYTE unk_0[0x28];
    class ANavMeshActor *Owner;         // 0x28
};

// VIEW: AEGameplayObject::eventTakeHit as a function of its own. The header objects/gameplay_object.h has it inline.
class AEGameplayObjectTakeHit {
public:
    UBOOL eventTakeHit();                                                       // 0x27d9b0
};

// One mood of an animation: 0x10 bytes. The names are invented.
struct FMoodNotify {
    BYTE Emotion;
    FLOAT Weight;                       // how often it is chosen; the name is invented
    FLOAT Duration;
    INT unk_c;
};

// VIEW: to be joined with math/app_math.h
DOUBLE appCos(DOUBLE Value);                                            // 0x3cab60

// FVector::Normalize: makes the vector one unit long. Returns 0 for a vector that is too short. It is inline here because
// retail's compiler knew its body: retail keeps the copy at 0x2d230.
inline UBOOL FVector::Normalize()
{
    FLOAT SquareSum = X * X + Y * Y + Z * Z;
    if (SquareSum >= 1e-8) {
        FLOAT Scale = 1.0 / appSqrt(SquareSum);
        X *= Scale;
        Y *= Scale;
        Z *= Scale;
        return 1;
    }
    return 0;
}

#endif // CAMPAIGN_GAME_PAWN_PAWN_HELPER_VIEWS_H
