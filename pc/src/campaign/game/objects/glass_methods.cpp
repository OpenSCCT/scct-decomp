// glass_methods.cpp -- AEGlass: a pane that breaks when something runs into it
#include <math.h>
#include "../../math/app_math.h"
#include "../../object/class.h"
#include "glass.h"

// AEGlass::NotifyBump: overrides the virtual function in slot 64. The speed of what bumps breaks
// the pane. A pawn must run along the pane, a guess, and each bump of anything else halves the
// resistance.
void AEGlass::NotifyBump(AActor *Other, INT Pill)
{
    AEGameplayObject::NotifyBump(Other, Pill);
    FCoords Coords = GMath.UnitCoords / Rotation;
    FVector Axis = Coords.XAxis;
    FLOAT Alignment = Axis | Other->Velocity.SafeNormal();
    FLOAT Speed = Other->Velocity.Size();
    if (Other->bIsGamePlayObject)
        Speed *= Other->Mass / ((AActor *)&Other->GetClass()->Defaults(0))->Mass;
    if (!Other->bIsPawn && Speed > ImpactResistance
            || Other->bIsPawn && fabs(Alignment) < 0.5f && Speed > ImpactResistance * 1.5f)
        eventTakeDamage(Speed, (APawn *)Other, Location, Location - Other->Location,
            Location - Other->Location, 0, 69);
    if (!Other->bIsPawn)
        ImpactResistance /= 2;
}
