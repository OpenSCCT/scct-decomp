// versus_sbase_mine_laser_find_end.cpp -- where the beam of a laser mine ends
struct FName;

#include "versus_sbase_hud_layout.h"

#pragma intrinsic(sqrt)

enum { TRACE_LaserEnd = 0x80096 };      // name invented

// ASMineLaser::FindLaserEnd (name invented): the beam ends where the trace meets something that is
// not a soft body.
void ASMineLaser::FindLaserEnd()
{
    {
        FCoords Coords = GMath.UnitCoords / Rotation;
        vAxeX = Coords.XAxis;
        vAxeY = Coords.YAxis;
        vAxeZ = Coords.ZAxis;
    }

    FCheckResult Hit(1.0f, 0);
    GetLevel()->SingleLineCheck(Hit, this, Location + vAxeX * fDistanceMax,
                                Location + vAxeX * 2.0f, TRACE_LaserEnd, FVector(0, 0, 0));
    while (Hit.Actor && IsKindOf(Hit.Actor, AESoftBodyActor::StaticClass())) {
        if (!Hit.Next)
            break;
        Hit = *Hit.Next;
    }

    if (Hit.Time == 1.0f) {
        vMurTouche = Location;
        fTailleFaisceau = fDistanceMax + 0.1;
    } else {
        vMurTouche = Hit.Location;
        fTailleFaisceau = ((Location - vMurTouche).Size());
    }
    if (pLaser)
        pLaser->fTailleFaisceau = fTailleFaisceau;
    fLastUpadtedLaser = Level->TimeSeconds;
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_MineLaserEnd(ASMineLaser *Mine)
{
    Escape(&GMath);
    Mine[0].FindLaserEnd();
    Mine[1].FindLaserEnd();
}
