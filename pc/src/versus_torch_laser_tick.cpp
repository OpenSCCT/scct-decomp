// versus_torch_laser_tick.cpp -- ASGadTorcheLaser::execNativeTickTorcheLaser and the laser's sound
#include "versus_torch_laser_level.h"

extern "C" int __cdecl abs(int Value);

// Angle brought into the range of a signed 16-bit turn.
inline INT NormalizeAngle(INT Angle)
{
    Angle &= 0xffff;
    if (Angle < -32768)
        Angle += 0x10000;
    if (Angle > 32767)
        Angle -= 0x10000;
    return Angle;
}

// ASGadTorcheLaser::UpdateLaserSound: louder and lower the faster the player turns. Name invented.
void ASGadTorcheLaser::UpdateLaserSound(FLOAT Scale)
{
    INT Turn = abs(NormalizeAngle(Instigator->Rotation.Yaw - ((ASBasePawn *)Instigator)->iDesiredYawPitch));
    INT Level = Min((INT)(Turn * Scale * 0.5f), 63);
    LaserBeam->SoundPitch = 64 - (Level >> 2);
    LaserBeam->SoundVolume = Level + 64;
}

// ASGadTorcheLaser::execNativeTickTorcheLaser: makes, shows and hides the beam and its corona
void ASGadTorcheLaser::execNativeTickTorcheLaser(FFrame &Stack, RESULT_DECL)
{
    P_GET_FLOAT(dt);
    P_FINISH;
    if (!Instigator) {
        if (LaserBeam) {
            LaserBeam->XLevel->DestroyActor(this, 0);
            LaserBeam = 0;
            XLevel->DestroyActor(this, 0);
        }
        if (CoronaLight) {
            CoronaLight->XLevel->DestroyActor(this, 0);
            CoronaLight = 0;
            XLevel->DestroyActor(this, 0);
        }
        return;
    }
    if (bInUse) {
        if (!LaserBeam)
            LaserBeam = (ASLaserBeam *)GetLevel()->SpawnActor(
                Cast<UClass>(UObject::StaticFindObject(&UClass::PrivateStaticClass, ANY_PACKAGE,
                                                       NAME_SBase, NAME_None, NAME_SLaserBeam, 0)),
                NAME_None, GMath_Zero, FRotator(0, 0, 0), 0, 0, 0, 0, 0);
        if (!CoronaLight)
            CoronaLight = (ASCoronaLight *)XLevel->SpawnActor(
                ASCoronaLight::StaticClass(), NAME_None, GMath_Zero, FRotator(0, 0, 0), 0, 0, 0, 0,
                0);
    }
    if (LaserBeam) {
        if (bInUse && ((ASBasePawn *)Instigator)->WeaponLoaded == 2) {
            LaserBeam->bHidden = 0;
            if (CoronaLight && Instigator && Instigator->Controller
                && Instigator->Controller->RemoteRole == ROLE_AutonomousProxy)
                CoronaLight->bCorona = 1;
            if (!LaserBeam->AmbientSound) {
                LaserBeam->AmbientSound = LaserBeam->LaserSound;
                LaserBeam->SoundVolume = 64;
                LaserBeam->SoundRadius = 24.0f;
            }
            UpdateLaserSound(dt);
        } else {
            LaserBeam->bHidden = 1;
            if (CoronaLight)
                CoronaLight->bCorona = 0;
            LaserBeam->AmbientSound = 0;
        }
    }
}

// Scaffolding for the link, not part of the unit.
Native Driver_TorchLaserTick() { return (Native)&ASGadTorcheLaser::execNativeTickTorcheLaser; }
