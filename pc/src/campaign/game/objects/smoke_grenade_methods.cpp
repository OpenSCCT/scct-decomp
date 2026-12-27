// smoke_grenade_methods.cpp -- AESmokeGrenade: a grenade that fills a room with smoke
#include "../../level/level.h"
#include "../../level/model.h"
#include "smoke_grenade.h"
#include "volume_trigger.h"

// AESmokeGrenade::CheckProjectionPoint: whether the actor sees a point of the cloud. The point
// moves to the wall when one is in the way from the start.
UBOOL AESmokeGrenade::CheckProjectionPoint(AActor *actor, FVector &end, FVector &start)
{
    FCheckResult Hit(1.0f);
    XLevel->SingleLineCheck(Hit, this, end, start, 0x20007, GDefaultVector);
    if (Hit.Actor && Hit.Location != end)
        end = Hit.Location;
    DetectionVolume->ColFlagNPCVision = 0;
    UBOOL Seen = actor->SeePoint(end, this);
    DetectionVolume->ColFlagNPCVision = 3;
    return Seen;
}

// AESmokeGrenade::ValidToActor: overrides the virtual function in slot 176. Whether somebody sees
// the grenade or the cloud. One call looks at one point of the cloud, the next call at the next.
EValidToActorReturn AESmokeGrenade::ValidToActor(AActor *actor, INT currentStep,
    UBOOL bCheckLuminosity,
    INT *NextStep)
{
    if (ChangeType == AI_CHANGED_FLYING_OBJECT)
        return AEInventoryItem::ValidToActor(actor, currentStep, bCheckLuminosity, NextStep);
    if (Region.ZoneNumber != actor->Region.ZoneNumber
            && !XLevel->Model->Zones[Region.ZoneNumber].Connectivity.Test(actor->Region.ZoneNumber))
        return EVAR_False;
    if (currentStep == 0 && actor->SeePoint(Location, this))
        return EVAR_True;
    if (fRatio > 0) {
        TArray<FVector> Points;
        FLOAT Radius = fSmokeRadius * fRatio;
        Points.AddItem(Location + FVector(0, 0, Radius));
        Points.AddItem(Location + FVector(Radius, 0, 0));
        Points.AddItem(Location + FVector(-Radius, 0, 0));
        Points.AddItem(Location + FVector(0, Radius, 0));
        Points.AddItem(Location + FVector(0, -Radius, 0));
        Points.AddItem(Location + FVector(Radius, Radius, Radius));
        Points.AddItem(Location + FVector(Radius, -Radius, Radius));
        Points.AddItem(Location + FVector(-Radius, Radius, Radius));
        Points.AddItem(Location + FVector(-Radius, -Radius, Radius));
        if (CheckProjectionPoint(actor, Points(currentStep), Location))
            return EVAR_True;
        if (++currentStep == Points.Num())
            return EVAR_False;
        return EVAR_Pending;
    }
    return EVAR_False;
}
