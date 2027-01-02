// wall_hit_methods.cpp -- AEWallHit: the sound of a shot where it hits
#include "../../engine/engine.h"
#include "../../level/level.h"
#include "../../math/core_math.h"
#include "../../sound/audio_subsystem.h"
#include "../../sound/noise.h"
#include "wall_hit.h"

// AEWallHit::PostScriptDestroyed: the sound of the hit, and the noise that it makes. The vtable and the C++ block of the
// script class name it.
void AEWallHit::PostScriptDestroyed()
{
    if (!Owner || SurfaceType == 255)
        return;
    if (Owner->bIsPlayerPawn)
        SoundRadiusInaudible = -1.0f;
    else
        SoundRadiusInaudible = 1500.0f;
    UAudioSubsystem *Audio = XLevel->Engine->Audio;
    if (Audio) {
        if (Owner->bIsPlayerPawn)
            Audio->PlaySound(this, SndBullet, 8, 0.0f, 0, dbValue, 0);
        else if (UseOcc)
            Audio->PlaySound(this, SndBullet, 0, 0.0f, 0, 0.0f, 0);
        else
            Audio->PlaySound(this, SndBullet, 8, 0.0f, 0, 0.0f, 0);
    }
    FVector Direction = Location - Owner->Location;
    Direction.Normalize();
    MakeNoise(GetNoiseRadius(dbValue), 121, Location, Owner, Direction, 0, 1);
}
