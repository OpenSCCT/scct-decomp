// mobile_turret_swing.cpp -- AEMobileTurret: the turret that swings on a rail
#include "../../engine/engine.h"
#include "../../level/level.h"
#include "../../mesh/skeletal_mesh.h"
#include "../../object/class.h"
#include "../../sound/audio_subsystem.h"
#include "mobile_turret.h"

// AEMobileTurret::performPhysics: overrides the virtual function in slot 83. The turret swings about the middle
// of its rail while it works. Sounds go with the move and with the turn at the ends.
void AEMobileTurret::performPhysics(FLOAT DeltaSeconds)
{
    if (Physics == PHYS_None || !iRailLength || eState == STATE_Malfunctioning || eState == STATE_Deactivated)
        return;
    UAudioSubsystem *Audio = XLevel->Engine->Audio;
    if (Audio && !Audio->IsPlaying(this, Sound_Rot_Loop))
        PlayActorSound(Sound_Rot_Loop, 0, 0, 0, 0, 0);
    fIncrementer += DeltaSeconds * fRailMoveTime;
    FLOAT Swing = appSin(fIncrementer);
    if (Swing > 0.98f || Swing < -0.98f) {
        UAudioSubsystem *Audio = XLevel->Engine->Audio;
        if (Audio && !Audio->IsPlaying(this, SoundReverse))
            PlayActorSound(SoundReverse, 0, 0, 0, 0, 0);
    }
    SetLocation(InitialLocation + FVector(0, 1.0f, 0) * Swing * iRailLength);
}
