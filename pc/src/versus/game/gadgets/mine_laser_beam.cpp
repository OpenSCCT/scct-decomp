// mine_laser_beam.cpp -- the beam of a laser mine: its spawning, its upkeep and the
// search for a pawn that crosses it

#include "../../math/core_math.h"

#include "../hud/hud_layout.h"

extern "C" double __cdecl atan2(double Y, double X);
#pragma intrinsic(atan2, sqrt)

inline FLOAT appAtan2(FLOAT Y, FLOAT X) { return (FLOAT)atan2(Y, X); }

inline FLOAT Square(FLOAT Value) { return Value * Value; }

enum { TRACE_Presence = 0x40001 };      // name invented

// Units of FRotator in a radian.
#define ROTATOR_PER_RADIAN (65535.0f / (2.0f * 3.1415926535897932f))

// FVector::Rotation
inline FRotator FVector::Rotation()
{
    FRotator R;
    R.Yaw = (INT)(appAtan2(Y, X) * ROTATOR_PER_RADIAN);
    R.Pitch = (INT)(appAtan2(Z, appSqrt(X * X + Y * Y)) * ROTATOR_PER_RADIAN);
    R.Roll = 0;
    return R;
}

// ASMineLaser::execSpawnLaser
void ASMineLaser::execSpawnLaser(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;

    FindLaserEnd();
    pLaser = (ASLaserBeam_MineLaser *)GetLevel()->SpawnActor(
        ASLaserBeam_MineLaser::StaticClass(), NAME_None, Location,
        (vMurTouche - Location).Rotation(), 0, 0, 0, this, Instigator);
}

// ASMineLaser::execCheckPresence: tells the script about the first enemy the beam meets.
void ASMineLaser::execCheckPresence(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;

    for (INT i = 0; i < GetLevel()->DynamicActors.Num(); i++) {
        AActor *Actor = GetLevel()->DynamicActors(i);
        if (Actor && (bMineDefenseur && IsKindOf(Actor, ASPawnAttaque::StaticClass())
                      || !bMineDefenseur && IsKindOf(Actor, ASPAWNDEFENSE::StaticClass()))) {
            if ((Actor->Location - Location).SizeSquared()
                < Square(fTailleFaisceau + Actor->CollisionRadius)) {
                FVector ToActor = Actor->Location - Location;
                FLOAT Distance = ToActor.Size();
                FLOAT Facing = ToActor / Distance | vAxeX;
                if (Distance < 200.0 && Facing >= 0.0 || Facing > 0.9) {
                    FCheckResult Hit(1.0f, 0);
                    if (Actor->GetPrimitive()->LineCheck(Hit, Actor, vMurTouche, Location,
                                                         GMath_Zero, 0, TRACE_Presence) == 0
                        && Hit.Actor == Actor) {
                        eventDetectedPawnInLaser();
                        break;
                    }
                }
            }
        }
    }
}

// ASMineLaser::Tick: explodes once what carries the mine moves and renews the beam's end every two
// seconds.
UBOOL ASMineLaser::Tick(FLOAT DeltaTime, ELevelTick TickType)
{
    if (!AActor::Tick(DeltaTime, TickType))
        return 0;
    if (Role == ROLE_Authority) {
        if (MoverWhereIAm
            && (MoverWhereIAm->Velocity.X != 0.0f || MoverWhereIAm->Velocity.Y != 0.0f
                || MoverWhereIAm->Velocity.Z != 0.0f))
            Explosion();
        if (Level->TimeSeconds - fLastUpadtedLaser > 2.0)
            FindLaserEnd();
    }
    return 1;
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_MineLaserBeam(Native *Natives, ASMineLaser *Mine, FLOAT DeltaTime,
                          ELevelTick TickType)
{
    Escape(&GMath);
    Natives[0] = (Native)&ASMineLaser::execSpawnLaser;
    Natives[1] = (Native)&ASMineLaser::execCheckPresence;
    Mine[0].ASMineLaser::Tick(DeltaTime, TickType);
    Mine[1].ASMineLaser::Tick(DeltaTime, TickType);
}

#include "../hud/hud_layout.h"

#pragma intrinsic(sqrt)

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

void Driver_MineLaserEnd(ASMineLaser *Mine)
{
    Escape(&GMath);
    Mine[0].FindLaserEnd();
    Mine[1].FindLaserEnd();
}

// The link reads the functions below as context. Other sources record them.

// ASMineLaser::eventDetectedPawnInLaser
__declspec(noinline) void ASMineLaser::eventDetectedPawnInLaser()
{
    ProcessEvent(FindFunctionChecked(NAME_DetectedPawnInLaser, 0), 0, 0);
}

// Scaffolding for the link, not part of the unit.
void Driver_MineLaserEvent(ASMineLaser *Mine)
{
    Mine[0].eventDetectedPawnInLaser();
    Mine[1].eventDetectedPawnInLaser();
}
