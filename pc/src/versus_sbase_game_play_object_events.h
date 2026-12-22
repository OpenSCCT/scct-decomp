// versus_sbase_game_play_object_events.h -- the script events a game play object sends, and the
// function lookup some of them have in line
#ifndef VERSUS_SBASE_GAME_PLAY_OBJECT_EVENTS_H
#define VERSUS_SBASE_GAME_PLAY_OBJECT_EVENTS_H

#include "versus_sbase_hud_layout.h"

// Set while script functions may be looked up. Descriptive name.
extern UBOOL GScriptFunctionLookupEnabled;

UObject *__stdcall FindFieldInHash(UStruct *Struct, FFieldHash *Hash, FName InName);

inline UBOOL UObject::IsAInline(UClass *SomeBase) const
{
    for (UStruct *C = Class; C; C = C->GetSuperStruct())
        if (C == SomeBase)
            return 1;
    return 0;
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
    return Found && (Found->GetClass()->ClassCastFlags & CLASS_IsAUFunction) ? (UFunction *)Found : 0;
}

// UObject::FindFunctionChecked in line: retail calls the function for the other events and has its
// body in place of the call for TriggerEvent and UntriggerEvent.
inline UFunction *FindFunctionInline(UObject *Object, FName InName, INT Global)
{
    if (!GScriptFunctionLookupEnabled)
        return 0;
    return CastFunction(Object->FindInStateOrClass(InName, Global));
}

struct ASPlayerController_eventClientShake_Parms {
    INT   Strength;
    INT   Speed;
    INT   FadeOut;
    UBOOL bTilt;
    UBOOL bShake;
    UBOOL bRumble;
};

inline void ASPlayerController::eventClientShake(INT Strength, INT Speed, INT FadeOut, UBOOL bTilt,
                                                 UBOOL bShake, UBOOL bRumble)
{
    ASPlayerController_eventClientShake_Parms Parms;
    Parms.Strength = Strength;
    Parms.Speed = Speed;
    Parms.FadeOut = FadeOut;
    Parms.bTilt = bTilt;
    Parms.bShake = bShake;
    Parms.bRumble = bRumble;
    ProcessEvent(FindFunctionChecked(NAME_ClientShake, 0), &Parms, 0);
}

struct AActor_eventNotifyNoise_Parms {
    FLOAT Loudness;
};

inline void AActor::eventNotifyNoise(FLOAT Loudness)
{
    AActor_eventNotifyNoise_Parms Parms;
    Parms.Loudness = Loudness;
    ProcessEvent(FindFunctionChecked(NAME_NotifyNoise, 0), &Parms, 0);
}

struct AActor_eventTakeDamage_Parms {
    INT     Damage;
    APawn  *EventInstigator;
    FVector HitLocation;
    FVector Momentum;
    BYTE    DamageType;
    INT     PillTag;
};

inline void AActor::eventTakeDamage(INT Damage, APawn *EventInstigator, FVector HitLocation,
                                    FVector Momentum, BYTE DamageType, INT PillTag)
{
    AActor_eventTakeDamage_Parms Parms;
    Parms.Damage = Damage;
    Parms.EventInstigator = EventInstigator;
    Parms.HitLocation = HitLocation;
    Parms.Momentum = Momentum;
    Parms.DamageType = DamageType;
    Parms.PillTag = PillTag;
    ProcessEvent(FindFunctionChecked(NAME_TakeDamage, 0), &Parms, 0);
}

struct AActor_eventTriggerEvent_Parms {
    FName   EventName;
    AActor *Other;
    APawn  *EventInstigator;
};

inline void AActor::eventTriggerEvent(FName EventName, AActor *Other, APawn *EventInstigator)
{
    AActor_eventTriggerEvent_Parms Parms;
    Parms.EventName = EventName;
    Parms.Other = Other;
    Parms.EventInstigator = EventInstigator;
    ProcessEvent(FindFunctionInline(this, NAME_TriggerEvent, 0), &Parms, 0);
}

inline void AActor::eventUntriggerEvent(FName EventName, AActor *Other, APawn *EventInstigator)
{
    AActor_eventTriggerEvent_Parms Parms;
    Parms.EventName = EventName;
    Parms.Other = Other;
    Parms.EventInstigator = EventInstigator;
    ProcessEvent(FindFunctionInline(this, NAME_UntriggerEvent, 0), &Parms, 0);
}

struct ASTriggerLight_eventLightOff_Parms {
    UBOOL unk_1;
};

inline void ASTriggerLight::eventLightOff(UBOOL unk_1)
{
    ASTriggerLight_eventLightOff_Parms Parms;
    Parms.unk_1 = unk_1;
    ProcessEvent(FindFunctionChecked(NAME_LightOff, 0), &Parms, 0);
}

inline void ASGamePlayObject::eventWaitReset()
{
    ProcessEvent(FindFunctionChecked(NAME_WaitReset, 0), 0, 0);
}

inline void ASGamePlayObject::eventStoppedMoving()
{
    ProcessEvent(FindFunctionChecked(NAME_StoppedMoving, 0), 0, 0);
}

struct ASGamePlayObject_eventDamageEmitter_Parms {
    INT i;
};

inline void ASGamePlayObject::eventSpawnDamageEmitter(INT i)
{
    ASGamePlayObject_eventDamageEmitter_Parms Parms;
    Parms.i = i;
    ProcessEvent(FindFunctionChecked(NAME_SpawnDamageEmitter, 0), &Parms, 0);
}

inline void ASGamePlayObject::eventKillDamageEmitter(INT i)
{
    ASGamePlayObject_eventDamageEmitter_Parms Parms;
    Parms.i = i;
    ProcessEvent(FindFunctionChecked(NAME_KillDamageEmitter, 0), &Parms, 0);
}

#endif // VERSUS_SBASE_GAME_PLAY_OBJECT_EVENTS_H
