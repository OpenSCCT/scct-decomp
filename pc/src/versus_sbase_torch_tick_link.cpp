// versus_sbase_torch_tick_link.cpp -- link context of ASGadTorche::execNativeTickTorche: the
// callees that get the address of one of its locals. Not recorded.
#include "versus_sbase_torch_tick.h"

UBOOL MoveActorTo(ULevel *Level, AActor *Actor, FLOAT Distance, INT Angles, FCheckResult *Hit,
                  UBOOL bTest);
void ReadBone(USkeletalMeshInstance *Instance, DWORD Bone, UBOOL bRequireMesh, FCoords *Coords);

// FAKEMATCH: the original is ULevel::MoveActor, 0x11b780. This body only reads what it is given,
// fills in Hit and keeps no address.
__declspec(noinline) UBOOL ULevel::MoveActor(AActor *Actor, const FVector &Delta,
                                             const FRotator &NewRotation, FCheckResult &Hit,
                                             UBOOL bTest, UBOOL bIgnorePawns, UBOOL bIgnoreBases,
                                             UBOOL bNoFail, UBOOL bUnused)
{
    FCheckResult Result = Hit;
    UBOOL bMoved = MoveActorTo(this, Actor, Delta.X + Delta.Y + Delta.Z,
                               NewRotation.Pitch + NewRotation.Yaw + NewRotation.Roll, &Result,
                               bTest | bIgnorePawns | bIgnoreBases | bNoFail | bUnused);
    Hit = Result;
    return bMoved;
}

// FAKEMATCH: the original is ULevel::FarMoveActor, 0x11b4b0. This body only reads what it is given
// and keeps no address.
__declspec(noinline) UBOOL ULevel::FarMoveActor(AActor *Actor, const FVector &Destination,
                                                UBOOL bTest, UBOOL bNoCheck, UBOOL bUnk5)
{
    FCheckResult Result(1.0f, 0);
    return MoveActorTo(this, Actor, Destination.X + Destination.Y + Destination.Z, 0, &Result,
                       bTest | bNoCheck | bUnk5);
}

// FAKEMATCH: the original is USkeletalMeshInstance::GetBoneCoords, 0xb7b50. This body only shows
// that the result is written whole and its address is not kept.
__declspec(noinline) FCoords USkeletalMeshInstance::GetBoneCoords(DWORD Bone, UBOOL bRequireMesh)
{
    FCoords Coords;
    ReadBone(this, Bone, bRequireMesh, &Coords);
    return Coords;
}

void TurnCoords(FCoords *Coords, INT Pitch, INT Yaw, INT Roll);

// FAKEMATCH: the original is FCoords::operator/, 0x411a0. This body only reads the rotation and
// keeps no address.
__declspec(noinline) FCoords FCoords::operator/(const FRotator &R) const
{
    FCoords Coords = *this;
    TurnCoords(&Coords, R.Pitch, R.Yaw, R.Roll);
    return Coords;
}

// UObject::IsA, 0x92b40
__declspec(noinline) UBOOL UObject::IsA(UClass *SomeBase) const
{
    if (!SomeBase || Class == SomeBase)
        return 1;
    return Class->PrimeProduct % SomeBase->Prime == 0;
}

// Scaffolding for the link: the escaped member pointers hold the bodies to the member convention.
void Escape(void *);
void Driver_TorchTickLink()
{
    UBOOL (ULevel::*Move)(AActor *, const FVector &, const FRotator &, FCheckResult &, UBOOL, UBOOL,
                          UBOOL, UBOOL, UBOOL) = &ULevel::MoveActor;
    UBOOL (ULevel::*FarMove)(AActor *, const FVector &, UBOOL, UBOOL, UBOOL) = &ULevel::FarMoveActor;
    FCoords (USkeletalMeshInstance::*Bone)(DWORD, UBOOL) = &USkeletalMeshInstance::GetBoneCoords;
    FCoords (FCoords::*Turn)(const FRotator &) const = &FCoords::operator/;
    Escape(&Turn);
    UBOOL (UObject::*Test)(UClass *) const = &UObject::IsA;
    Escape(&Test);
    Escape(&Move);
    Escape(&FarMove);
    Escape(&Bone);
}
