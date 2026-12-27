// can_see_me.cpp -- whether a player can see an actor
#include "../build.h"
#include "../object/object_unmerged.h"
#include "../math/core_math.h"
#include "controller.h"

inline FLOAT Square(FLOAT Value) { return Value * Value; }

// TestCanSeeMe
// Whether a player looks at Actor: near enough for its size, in front of the view unless the
// camera is behind the player, and not hidden by the level.
UBOOL TestCanSeeMe(APlayerController *Player, AActor *Actor)
{
    if (!Player)
        return 0;
    if (Player->GetViewTarget() == Actor)
        return 1;
    FLOAT DistSq = (Actor->Location - Player->ViewTarget->Location).SizeSquared();
    return (DistSq < 100000.0 * (Actor->CollisionRadius + 3.6))
        && (Player->bBehindView
            || Square(Player->Rotation.Vector() | (Actor->Location - Player->ViewTarget->Location))
                >= 0.25f * DistSq)
        && Player->LineOfSightTo(Actor);
}

// Scaffolding for the link, not part of the unit.
UBOOL CheckLine(AController *Player, AActor *Other, AActor *View, FVector *Point);
// FAKEMATCH: the original is the 1456-byte function at 0xf14a0. This body and CheckLine are
// invented and only give the call the register convention retail has.
UBOOL AController::LineOfSightTo(AActor *Other, INT bUseLOSFlag)
{
    if (!Other)
        return 0;
    AActor *View = GetViewTarget();
    FVector ViewPoint = View->Location;
    if (View == ((APlayerController *)this)->ViewTarget)
        ViewPoint.Z += View->CollisionRadius;
    FVector *Point = &Other->Location;
    for (INT i = 0; i < 3; i++) {
        if (CheckLine(this, Other, View, Point + i))
            return i;
    }
    return CheckLine(this, View, Other, Point);
}
void Driver_TestCanSeeMe(APlayerController **Players, AActor *Actor, INT *Out)
{
    Out[0] = TestCanSeeMe(Players[0], Actor);
    Out[1] = TestCanSeeMe(Players[1], Players[2]);
    Out[2] = Players[1]->LineOfSightTo(Players[2], 1);
}
