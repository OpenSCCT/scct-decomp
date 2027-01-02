// door_opener_links.cpp -- AEDoorOpener: the doors that belong to an opener
// The names are those of the script class and its natives.

#include "../../object/checked_cast.h"
#include "base_door.h"
#include "door_opener.h"

// AEDoorOpener::ToggleInteraction (0x2f1670) -- lets the player use the opener, or not.
void AEDoorOpener::ToggleInteraction(UBOOL b)
{
    if (Interaction)
        ((AActor *)Interaction)->SetCollision(b);
}

// AEDoorOpener::GetLinkedOpener (0x2f17b0) -- the opener on the other side of a linked door.
AEDoorOpener *AEDoorOpener::GetLinkedOpener(AEDoorOpener *opener, const INT idx)
{
    AEBaseDoor *Door = 0;
    if (LinkedActors.Num() && idx <= LinkedActors.Num() - 1)
        Door = Cast<AEBaseDoor>((UObject *)LinkedActors(idx));
    if (!Door)
        return 0;
    return Door->FrontOpener != opener ? Door->FrontOpener : Door->BackOpener;
}

// AEDoorOpener::TriggerLinkedActors (0x2f18d0) -- tells all linked doors, then the other objects.
void AEDoorOpener::TriggerLinkedActors(APawn *pawn)
{
    for (INT i = 0; i < LinkedActors.Num(); i++)
        LinkedActors(i)->OpenerTrigger(this, pawn);
    TriggerObjects(pawn, 1);
}
