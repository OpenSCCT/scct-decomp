// versus_octree_line_touches_box.cpp -- the first test of the octree's line checks
#include "versus_level_collision_layout.h"

// LineTouchesBox (name invented): whether the line from Start along Dir meets a box
UBOOL LineTouchesBox(const FVector &Center, const FVector &Radii, const FVector &Start,
                     const FVector &Dir, const FVector &OneOverDir)
{
    FLOAT Enter = 0.f;
    FLOAT Leave = 1.f;
    FVector Offset = Start - Center;

    for (INT i = 0; i < 3; i++) {
        if ((&Dir.X)[i] != 0.f) {
            FLOAT Distance = (&Offset.X)[i];
            FLOAT Middle = Distance * (&OneOverDir.X)[i];
            FLOAT Reach = fabs((&OneOverDir.X)[i]) * (&Radii.X)[i];
            FLOAT First = -Middle - Reach;
            FLOAT Last = Reach - Middle;

            if (First > Enter)
                Enter = First;
            if (Last < Leave)
                Leave = Last;
            if (Leave < Enter)
                return 0;
        } else {
            FLOAT Distance = (&Offset.X)[i];
            if (!(fabs(Distance) <= (&Radii.X)[i]))
                return 0;
        }
    }
    return 1;
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_118020(const FVector *V)
{
    if (LineTouchesBox(V[0], V[1], V[2], V[3], V[4]) || LineTouchesBox(V[5], V[6], V[7], V[8], V[9]))
        Escape(0);
}
