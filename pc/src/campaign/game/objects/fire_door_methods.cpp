// fire_door_methods.cpp -- AEFireDoor: a door that cannot be used from one of its sides
#include "../../actor/pawns.h"
#include "fire_door.h"

// AEFireDoor::GetActions: overrides the function of AESwingingDoor. Nobody opens it slowly. From
// the blocked side nobody opens it at all.
void AEFireDoor::GetActions(APawn *pawn, stDoorAction &op, stDoorAction &st, stDoorAction &ba,
    stDoorAction &br, stDoorAction &cl, stDoorAction &pi, stDoorAction &opt)
{
    AESwingingDoor::GetActions(pawn, op, st, ba, br, cl, pi, opt);
    st.bDoAction = 0;
    eDoorSide Side = GetLocationSide(pawn->Location);
    if (NoInteractionSide == eSide_Both || Side == NoInteractionSide) {
        br.bDoAction = 0;
        ba.bDoAction = 0;
        op.bDoAction = 0;
    }
}
