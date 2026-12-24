// turret_methods.cpp -- AETurret: a turret with a console
#include "../../engine/engine.h"
#include "../../level/level.h"
#include "../../sound/audio_subsystem.h"
#include "turret.h"

// AETurret::EnteredState: overrides the virtual function in slot 186. Screen, glow and light show
// the state. The noise of a burst ends.
void AETurret::EnteredState(const eSensorState &newState)
{
    AESensor::EnteredState(newState);
    if (Skins.Num() < 6) {
        Skins.Empty();
        Skins.AddZeroed(6);
    }
    FstTurretEventInfo *Info = 0;
    switch (eState) {
    case STATE_Idle:
    case STATE_Patrol:
        Info = &TurretMatInfos(eTUREVT_On);
        break;
    case STATE_Alert:
        Info = &TurretMatInfos(eTUREVT_Engaged);
        break;
    case STATE_Malfunctioning:
        Info = &TurretMatInfos(eTUREVT_Malfunction);
        break;
    case STATE_Deactivated:
    case STATE_Destructed:
        Info = &TurretMatInfos(eTUREVT_Off);
        break;
    }
    Skins(3) = Info->ScreenMat;
    Skins(4) = Info->GlowMat;
    Skins(5) = Info->LightMat;
    UAudioSubsystem *Audio = XLevel->Engine->Audio;
    if (Audio && Audio->IsPlaying(this, SoundBurstStart))
        XLevel->Engine->Audio->PlaySound(this, SoundBurstEnd, 0, 0, 0, 0, 0);
}
