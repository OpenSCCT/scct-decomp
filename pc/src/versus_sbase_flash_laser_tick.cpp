// versus_sbase_flash_laser_tick.cpp -- the flash of a grenade fading away and the width of the beam of
// a mine laser
#include "versus_sbase_presence_tick.h"

// ASFlashLight_FragGrenade::Tick: the light fades within fTempsDisparition seconds
UBOOL ASFlashLight_FragGrenade::Tick(FLOAT DeltaTime, ELevelTick TickType)
{
    if (!AActor::Tick(DeltaTime, TickType))
        return 0;
    LightBrightness = 255.0 - (Level->TimeSeconds - fDateDepart) / fTempsDisparition * 255.0;
    return 1;
}

// ASLaserBeam_MineLaser::Tick: gives the beam the width the server sent
UBOOL ASLaserBeam_MineLaser::Tick(FLOAT DeltaTime, ELevelTick TickType)
{
    if (!AActor::Tick(DeltaTime, TickType))
        return 0;
    if (fTailleFaisceauPrev != fTailleFaisceau && fTailleFaisceau != 0.0f) {
        fTailleFaisceauPrev = fTailleFaisceau;
        FVector Scale = DrawScale3D;
        Scale.X = fTailleFaisceau;
        SetB0(Scale);
        GetLevel()->FarMoveActor(this, Location, 0, 0, 0);
    }
    return 1;
}
