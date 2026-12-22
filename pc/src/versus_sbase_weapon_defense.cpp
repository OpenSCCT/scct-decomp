// versus_sbase_weapon_defense.cpp -- the guards' weapons: accuracy, messages and what they do in
// every frame
#include "versus_sbase_defense_layout.h"

struct ASWeaponDefense_eventEventLocalMessage_Parms {
    FString Message;
    FLOAT   Time;
    BYTE    prio;
};

// ASWeaponDefense::GetAccuracy: grows with the speed of the guard and with the bullets of a burst
FLOAT ASWeaponDefense::GetAccuracy()
{
    FLOAT Accuracy = Instigator->Velocity.Size() / 600.0f + MinDispersion;
    Accuracy += BulletInARow * 0.1f;
    return Min(Accuracy, MaxDispersion);
}

// ASWeaponDefense::eventEventLocalMessage
void ASWeaponDefense::eventEventLocalMessage(const FString &Message, FLOAT Time, BYTE prio)
{
    ASWeaponDefense_eventEventLocalMessage_Parms Parms;
    Parms.Message = Message;
    Parms.Time = Time;
    Parms.prio = prio;
    ProcessEvent(FindFunctionChecked(NAME_EventLocalMessage, 0), &Parms, 0);
}

// ASWeaponDefense::execNativeTickSWeaponDefense: keeps the weapon at the guard's eyes, lets the
// burst wear off and shows what the weapon needs
void ASWeaponDefense::execNativeTickSWeaponDefense(FFrame &Stack, void *const Result)
{
    P_GET_FLOAT(DeltaTime);
    P_FINISH;
    if (Instigator) {
        FVector Eyes;
        Eyes = Instigator->Location + FVector(0.0f, 0.0f, Instigator->EyeHeight);
        GetLevel()->FarMoveActor(this, Eyes + Instigator->WalkBob, 0, 0, 0);
        FCheckResult Hit(1.0f, 0);
        FRotator View;
        if (Instigator->Controller && Instigator->Controller->RemoteRole != ROLE_AutonomousProxy) {
            View = ((ASPlayerController *)Instigator->Controller)->LocalMyDesiredRotation;
            View.Roll = 0;
        } else {
            INT Packed = ((ASBasePawn *)Instigator)->iDesiredYawPitch;
            View.Yaw = Packed & 0xffff;
            View.Pitch = (Packed >> 16) & 0xffff;
            if (View.Yaw > 0x7fff)
                View.Yaw -= 0x10000;
            View.Roll = 0;
        }
        GetLevel()->MoveActor(this, *GMath_Zero, View, Hit, 0, 0, 0, 0, 0);
    }
    if (BulletInARow != oldBulletInARow) {
        TimeAccReset = Level->TimeSeconds + RateOfFire;
        oldBulletInARow = BulletInARow;
    } else if (Level->TimeSeconds > TimeAccReset) {
        if (BulletInARow > 0) {
            BulletInARow--;
            oldBulletInARow = BulletInARow;
        }
        TimeAccReset = Level->TimeSeconds + 0.02;
    }
    if (Ammo == 0)
        eventEventLocalMessage(TextEmpty, 1.0f, 1);
    else if (ClipAmmo < MinimumAmmoFlashReticule)
        eventEventLocalMessage(TextReload, 1.0f, 0);
    if (SBPawn && SBPawn->Controller && SBPawn->Controller->RemoteRole != ROLE_AutonomousProxy) {
        ASGadTorcheLaser *Laser = ((ASPAWNDEFENSE *)SBPawn)->TorcheLaser;
        if (Laser && Laser->bInUse)
            Laser->ReplaceLaserLocal();
    }
}

// Scaffolding for the link, not part of the unit.
void RegisterWeaponNative(void (ASWeaponDefense::*Native)(FFrame &, void *const));
void RegisterWeaponAccuracy(FLOAT (ASWeaponDefense::*Accuracy)());
void Driver_WeaponDefense()
{
    RegisterWeaponNative(&ASWeaponDefense::execNativeTickSWeaponDefense);
    RegisterWeaponAccuracy(&ASWeaponDefense::GetAccuracy);
}
