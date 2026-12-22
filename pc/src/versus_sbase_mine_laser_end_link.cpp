// versus_sbase_mine_laser_end_link.cpp -- where the beam of a laser mine ends (retail 0x193930), as
// context for the functions that call it
struct FName;

#include "versus_sbase_hud_layout.h"

#pragma intrinsic(sqrt)

inline FLOAT appSqrt(FLOAT Value) { return (FLOAT)sqrt(Value); }

enum { TRACE_LaserEnd = 0x80096 };      // name invented

inline void SetLength(FLOAT &Length, double Value) { Length = Value; }

// FAKEMATCH: the original is the member at 0x193930, which this matches but for the order of six
// instructions
// ASMineLaser::FindLaserEnd: the beam ends where the trace meets something that is not a soft body.
__declspec(noinline) void ASMineLaser::FindLaserEnd()
{
    {
        FCoords Coords = GMath.UnitCoords / Rotation;
        vAxeX = Coords.XAxis;
        vAxeY = Coords.YAxis;
        vAxeZ = Coords.ZAxis;
    }
    {
        const FVector &Zero = GMath_Zero;
        FCheckResult Hit;
        Hit.Next = 0;
        Hit.Actor = 0;
        Hit.Location = Zero;
        Hit.Time = 1.0f;
        GetLevel()->SingleLineCheck(Hit, this, Location + vAxeX * fDistanceMax,
                                    Location + vAxeX * 2.0f, TRACE_LaserEnd, FVector(0, 0, 0));
        while (Hit.Actor && IsKindOf(Hit.Actor, AESoftBodyActor::StaticClass())) {
            if (!Hit.Next)
                break;
            Hit = *Hit.Next;
        }
        if (Hit.Time == 1.0f) {
            vMurTouche = Location;
            SetLength(fTailleFaisceau, fDistanceMax + 0.1);
        } else {
            vMurTouche = Hit.Location;
            SetLength(fTailleFaisceau, (Location - vMurTouche).Size());
        }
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
