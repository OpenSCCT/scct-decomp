// volume.cpp -- an actor entered in the volumes that hold it

#include "../collision/level_collision_layout.h"

inline FCheckResult::FCheckResult(FLOAT InTime, FCheckResult *InNext)
    : Next(InNext), Actor(0), Location(GMath_Zero), Normal(GMath_Zero), Primitive(0),
      Time(InTime), Item(-1), Material(0), bNonBlocking(0)
{
}

// FAKEMATCH: the original calls AVolume::Encompasses (0x12eec0) in both functions, and the link
// expands only the call in the second
static __forceinline UBOOL EncompassesInline(AVolume *Volume, FVector Point)
{
    if (!Volume->Brush)
        return 0;

    FCheckResult Hit(1.f);
    return !Volume->Brush->PointCheck(Hit, Volume, Point, GMath_Zero, 0);
}

// AActor::SetVolumes: the volumes to look at are given
void AActor::SetVolumes(const TArray<AVolume *> &Volumes)
{
    for (INT i = 0; i < Volumes.Num(); i++) {
        AVolume *Volume = Volumes(i);
        if (bCollideActors && Volume->bCollideActors && Volume->Encompasses(Location)) {
            if (bCollideActors && Volume->bCollideActors) {
                Volume->Touching.AddItem(this);
                Touching.AddItem(Volume);
            }
        }
    }
}

// AActor::SetVolumes: every volume of the level is looked at
void AActor::SetVolumes()
{
    for (INT i = 0; i < XLevel->Actors.Num(); i++) {
        AVolume *Volume = Cast<AVolume>(XLevel->Actors(i));
        if (Volume && EncompassesInline(Volume, Location)) {
            if (bCollideActors && Volume->bCollideActors) {
                Volume->Touching.AddItem(this);
                Touching.AddItem(Volume);
            }
        }
    }
}

// Not a reconstruction and never a unit: the link takes the register convention from this body.

// AVolume::Encompasses
UBOOL AVolume::Encompasses(FVector Point)
{
    if (!Brush)
        return 0;

    FCheckResult Hit(1.f);
    return !Brush->PointCheck(Hit, this, Point, GMath_Zero, 0);
}
