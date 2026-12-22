// versus_sbase_disk.cpp -- behaviour of the disks a mission hides among its triggers
#include "versus_sbase_disk.h"

// ASDisk::IsNetRelevantFor: a carried disk is as relevant as its carrier.
UBOOL ASDisk::IsNetRelevantFor(APlayerController *RealViewer, AActor *Viewer,
                               const FVector &SrcLocation)
{
    if (bAlwaysRelevant)
        return 1;
    if (bHidden)
        return 0;
    APawn *Carrier = (APawn *)Base;
    if (Carrier && Carrier->IsA(APawn::StaticClass()))
        return Carrier->bCachedRelevant;
    return 1;
}

// ASDisk::Tick: hides the disk of a client once it is neither carried nor active.
UBOOL ASDisk::Tick(FLOAT DeltaTime, ELevelTick TickType)
{
    if (!AActor::Tick(DeltaTime, TickType))
        return 0;
    if (Role != ROLE_Authority) {
        if (!Base && !bHidden && !bActive)
            bHidden = 1;
        else if (Base || bActive) {
            if (bHidden)
                bHidden = 0;
        }
    }
    return 1;
}

// ASDisk::Desactivate
void ASDisk::Desactivate()
{
    bHidden = 1;
    if (PickupInteraction) {
        bPickable = 0;
        PickupInteraction->bCanPickup = 0;
    }
    ASObjectiveTrigger::Desactivate();
}
