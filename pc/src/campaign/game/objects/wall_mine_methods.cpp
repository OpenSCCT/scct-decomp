// wall_mine_methods.cpp -- AEWallMine: a mine on a wall that reacts to movement
#include "wall_mine.h"

// AEWallMine::ValidToActor: the virtual function in slot 180. Whether somebody sees the mine: it stands in light
// or sends out its beam.
EValidToActorReturn AEWallMine::ValidToActor(AActor *actor, INT currentStep, INT *NextStep)
{
    if (actor->CheckVisibilityCone(Location) && actor->SeePoint(Location, this)
            && (Emitting || GetPointLuminosity(Location) > 0))
        return EVAR_True;
    return EVAR_False;
}
