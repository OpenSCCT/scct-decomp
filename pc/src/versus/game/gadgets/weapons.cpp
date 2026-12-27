// weapons.cpp -- the guards' weapons: accuracy, messages and what they do in
// every frame

#include "defense_layout.h"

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
        GetLevel()->MoveActor(this, GMath_Zero, View, Hit, 0, 0, 0, 0, 0);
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

// The link reads the functions below as context. Other sources record them.

void AnyMemory(FCheckResult Hit);

// FCheckResult::FCheckResult (0x927b0, recorded from collision/check_result.cpp)
__declspec(noinline) FCheckResult::FCheckResult(FLOAT InTime, FCheckResult *InNext)
    : Next(InNext), Actor(0), Location(GMath_Zero), Normal(GMath_Zero), Primitive(0),
      Time(InTime), Item(-1), Material(0)
{
    *(UBOOL *)unk_34 = 0;
}

// ULevel::MoveActor (0x11b780)
// FAKEMATCH: the original is the move itself, 4328 bytes, 0x11b780.
__declspec(noinline) UBOOL ULevel::MoveActor(AActor *Actor, const FVector &Delta,
                                             const FRotator &NewRotation, FCheckResult &Hit,
                                             UBOOL bTest, UBOOL bIgnorePawns, UBOOL bIgnoreBases,
                                             UBOOL bNoFail, FVector *Refused)
{
    AnyMemory(Hit);
    if (bTest || bNoFail || bIgnorePawns || bIgnoreBases || Refused)
        return Actors.Num();
    Hit.Time = 1.0f;
    Actor->Location.X += Delta.X;
    Actor->Location.Y += Delta.Y;
    Actor->Location.Z += Delta.Z;
    Actor->Rotation = NewRotation;
    AnyMemory(Hit);
    return 1;
}

// ULevel::FarMoveActor (0x11b4b0)
// FAKEMATCH: the original is recorded from level/level_movement_far_move_actor.cpp, 0x11b4b0.
__declspec(noinline) UBOOL ULevel::FarMoveActor(AActor *Actor, const FVector &Destination,
                                                UBOOL bTest, UBOOL bNoCheck, UBOOL bUnk5)
{
    AnyMemory(FCheckResult());
    if (bTest || bNoCheck || bUnk5)
        return Actors.Num();
    Actor->Location.X = Destination.X;
    Actor->Location.Y = Destination.Y;
    Actor->Location.Z = Destination.Z;
    AnyMemory(FCheckResult());
    return 1;
}
