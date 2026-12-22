// versus_interact_object_range.cpp -- how much room there is in front of an interaction object
#include "versus_sbase_hud_drawing_layout.h"

// ASInteractObject::VirtualSlot79: measures how much room there is in front of the object, in ten
// directions a quarter turn to either side. The lines run from the far end to the object.
void ASInteractObject::VirtualSlot79()
{
    FRotator Direction = Rotation;
    Direction.Yaw -= 0x4000;
    FLOAT Range;
    if (Rotation.Vector().Z > 0.6f)
        Range = 150.0f;
    else
        Range = ItRadius;
    for (INT i = 0; i < 10; i++) {
        FCheckResult Hit(1.0f, 0);
        FVector Start = Location + Direction.Vector() * Range;
        FVector End = Location + Direction.Vector() * 5.0f;
        GetLevel()->SingleLineCheck(Hit, this, End, Start, 0x86, GMath_Zero);
        MaxDistToInteract[i] = Hit.Time != 1.0f ? (Hit.Location - Location).Size() : Range;
        Direction.Yaw += 0xccc;
    }
}

// Scaffolding for the link, not part of the unit.
void Driver_InteractObjectRange(ASInteractObject *Object)
{
    Object->ASInteractObject::VirtualSlot79();
    Object[1].ASInteractObject::VirtualSlot79();
}
