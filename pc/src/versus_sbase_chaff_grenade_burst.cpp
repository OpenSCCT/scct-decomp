// versus_sbase_chaff_grenade_burst.cpp -- the burst of the guards' chaff grenade
#include "versus_sbase_defense_layout.h"

extern "C" double __cdecl atan2(double, double);
#pragma intrinsic(sqrt, atan2)

#define ROTATOR_PER_RADIAN 10430.219f   // 65535 / (2 pi)

inline FLOAT appAtan2(FLOAT Y, FLOAT X) { return (FLOAT)atan2(Y, X); }
inline FLOAT Square(FLOAT Value) { return Value * Value; }
inline FLOAT appSqrt(FLOAT Value) { return (FLOAT)sqrt(Value); }

UObject *__stdcall FindFieldInHash(UStruct *Struct, FFieldHash *Hash, FName InName);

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

inline UObject *UObject::FindInStateOrClass(FName InName, INT Global)
{
    if (StateFrame && StateFrame->StateNode && !Global) {
        UObject *Found = FindFieldInHash(StateFrame->StateNode, &StateFrame->StateNode->FieldHash,
                                         InName);
        if (Found)
            return Found;
    }
    return FindFieldInHash(Class, &Class->FieldHash, InName);
}

inline UFunction *CastFunction(UObject *Found)
{
    if (Found && (Found->GetClass()->ClassCastFlags & CLASS_IsAUFunction))
        return (UFunction *)Found;
    return 0;
}

// Runs a script function of an object by its name, if it has one. Retail has it inline here and
// calls ASProjGrenade::CallScriptFunc, which does the same, everywhere else. Name invented.
inline void CallObjectFunction(UObject *Object, FName FunctionName, void *Parms)
{
    INT NoParms;
    void *Args = Parms ? Parms : &NoParms;
    UFunction *Function = CastFunction(Object->FindInStateOrClass(FunctionName, 0));
    if (Function)
        Object->ProcessEvent(Function, Args, 0);
}

// FVector::Rotation, in units of 1/65536 of a turn
inline FRotator FVector::Rotation()
{
    FRotator Result;
    Result.Yaw = (INT)(appAtan2(Y, X) * ROTATOR_PER_RADIAN);
    Result.Pitch = (INT)(appAtan2(Z, appSqrt(X * X + Y * Y)) * ROTATOR_PER_RADIAN);
    Result.Roll = 0;
    return Result;
}

// ASProjChaffe::Burst: makes the burst heard and seen, and puts out the torches within range
void ASProjChaffe::Burst(const FVector &HitLocation)
{
    INT i = 0;
    TOwnedArray<AActor *> Actors(GetLevel()->Actors);
    if (SmokeLaunchEmitter)
        SmokeLaunchEmitter = 0;
    FLOAT Loudness = 1.0f;
    CallScriptFunc(this, NAME_NotifyNoise, &Loudness);
    for (AController *C = Level->ControllerList; C; C = C->nextController)
        if (C && C->bIsPlayer)
            C->CheckHearSound(this, 1, SoundExplode, FVector(1.0f, 100.0f, 1.0f), 100.0f, 1, 0);
    GetLevel()->SpawnActor(ASChaffeEmitter::StaticClass(), NAME_None, HitLocation,
                       ((FVector &)HitLocation).Rotation(), 0, 0, 0, 0, Instigator);
    while (i < Actors.Num()) {
        AActor *Actor = Actors(i++);
        if (Actor && !Actor->bHidden) {
            if ((Actor->Location - Location).SizeSquared() < Square(Range + Actor->CollisionRadius)
                && IsKindOf(Actor, ASGadTorche::StaticClass()))
                CallObjectFunction(Actor, NAME_Malfunction, &GadTorcheDisableTime);
        }
    }
}

// Scaffolding for the link, not part of the unit.
void Driver_ChaffGrenadeBurst(ASProjChaffe *Chaff)
{
    Chaff->ASProjChaffe::Burst(*GMath_Zero);
}
