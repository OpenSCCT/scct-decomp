// versus_sbase_chaff_grenade.cpp -- the guards' chaff grenade: it upsets the electronics around it
#include "versus_sbase_defense_layout.h"

// FArray::~FArray (0x3bd0)
inline FArray::~FArray()
{
    if (Data) {
        GMalloc->Free(Data);
        Data = 0;
    }
    ArrayNum = ArrayMax = 0;
}

template<class T> inline TArray<T>::~TArray()
{
    FArray::Remove(0, ArrayNum, sizeof(T));
}

inline void ASProjChaffe::eventGotoBrouille()
{
    ProcessEvent(FindFunctionChecked(NAME_GotoBrouille, 0), 0, 0);
}

// ASProjChaffe::Explode: bursts once and starts to disturb what is around it
void ASProjChaffe::Explode(const FVector &HitLocation, const FVector &HitNormal)
{
    if (Exploded)
        return;
    Exploded = 1;
    bHidden = 1;
    ProjectileSpeed = 0.0f;
    Burst(HitLocation);
    bTimerLoop = 0;
    TimerCounter = 0.0f;
    TimerRate = TempsBrouillage;
    eventGotoBrouille();
}

// ASProjChaffe::execNativeStateBrouillageTick: upsets the view of every guard in range that the
// grenade can see
void ASProjChaffe::execNativeStateBrouillageTick(FFrame &Stack, void *const Result)
{
    P_FINISH;
    FCheckResult Hit;
    Hit.Actor = 0;
    FLOAT RangeSquared = Range * Range;
    TOwnedArray<AActor *> Pawns(GetLevel()->Pawns);
    for (INT i = 0; i < Pawns.Num(); i++) {
        ASBasePawn *Pawn = (ASBasePawn *)Pawns(i);
        if (!Pawn || Pawn->bHidden || !IsKindOf(Pawn, ASPAWNDEFENSE::StaticClass()))
            continue;
        if (Range == 0 || (Pawn->Location - Location).SizeSquared() < RangeSquared) {
            GetLevel()->SingleLineCheck(Hit, this, Pawn->Location, Location, 0x286, *GMath_Zero);
            if (!Hit.Actor || Hit.Actor == Pawn) {
                AController *Controller = Pawn->Controller;
                if (Controller) {
                    CallScriptFunc(Pawn->Controller, NAME_SetHudPerturbation, &TimeToDisipation);
                    CallScriptFunc(Controller, NAME_ClientChaffed, 0);
                }
            }
        }
    }
}

// Scaffolding for the link, not part of the unit.
void RegisterChaffNative(void (ASProjChaffe::*Native)(FFrame &, void *const));
void Driver_ChaffGrenade(ASProjChaffe *Chaff)
{
    RegisterChaffNative(&ASProjChaffe::execNativeStateBrouillageTick);
    Chaff->ASProjChaffe::Explode(*GMath_Zero, *GMath_Zero);
}
