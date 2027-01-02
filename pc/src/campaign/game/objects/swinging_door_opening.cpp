// swinging_door_opening.cpp -- AESwingingDoor: how far the door lets sound pass
#include "door_listening.h"
#include "../../mesh/static_mesh.h"
#include "swinging_door.h"

// Whether the door is known to be open, or its factor is set by hand. The function and its name are invented.
static __forceinline eDoorOpening FindOpening(AESwingingDoor *Door, FLOAT &Factor)
{
    if (IsListenedThrough(Door))
        return DOPEN_Open;
    if (Door->GlassBroken)
        return DOPEN_Open;
    if (Door->LinkedGlass && Door->LinkedGlass != Door && Door->LinkedGlass->GetOpeningFactor(0) == 0)
        Door->GlassBroken = 1;
    if (Door->GlassBroken)
        return DOPEN_Open;
    if (Door->ForcedOpeningFactor != 1.0f) {
        Factor = Door->ForcedOpeningFactor;
        return DOPEN_Forced;
    }
    return DOPEN_Unknown;
}

// AESwingingDoor::GetOpeningFactor: overrides the virtual function in slot 136. How much of the opening the
// door still shuts for sound: 1 is all of it. A door that a player listens through does not shut it.
FLOAT AESwingingDoor::GetOpeningFactor(UBOOL DontCheckOther)
{
    FLOAT Factor;
    eDoorOpening Opening = FindOpening(this, Factor);
    if (Opening == DOPEN_Open)
        return 0;
    if (Opening == DOPEN_Unknown) {
        FVector Facing = Rotation.Vector();
        FVector ClosedFacing = ClosedRotation.Vector();
        Factor = Facing | ClosedFacing;
        if (Factor < 0)
            Factor = 0;
    }
    if (!DontCheckOther && OcclusionLinkedDoor) {
        FLOAT OtherFactor = OcclusionLinkedDoor->GetOpeningFactor(1);
        if (OtherFactor < Factor)
            return OtherFactor;
    }
    return Factor;
}
