// versus_noise_emitter_spawn.cpp -- spawns a noise emitter where the launcher's shot hit
//
// ULevel::SpawnActor was compiled with FName declared a structure, which its caller here follows.
struct FName;

#include "versus_sbase_launchers_layout.h"

UObject *__stdcall FindFieldInHash(UStruct *Struct, FFieldHash *Hash, FName InName);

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

// UObject::FindFunctionChecked (0x16830), which the link expands into its only call here
inline UFunction *UObject::FindFunctionChecked(FName InName, INT Global)
{
    if (!GScriptFunctionLookupEnabled)
        return 0;
    return CastFunction(FindInStateOrClass(InName, Global));
}

// ASGadNoiseEmitter::eventLocalSystemMessage
inline void ASGadNoiseEmitter::eventLocalSystemMessage()
{
    ProcessEvent(FindFunctionChecked(NAME_LocalSystemMessage, 0), 0, 0);
}

// SBase.SGadNoiseEmitter.SpawnNoiseEmitter: spawns the emitter, attaches it to the object it was
// shot at and lets every player hear the shot
void ASGadNoiseEmitter::execSpawnNoiseEmitter(FFrame &Stack, RESULT_DECL)
{
    P_GET_OBJECT(UClass, EmitterClass);
    P_GET_OBJECT(APawn, P);
    P_GET_VECTOR(Loc);
    P_GET_ROTATOR(Rot);
    P_GET_OBJECT(AActor, HitActor);
    P_FINISH;

    FVector Origin = Loc;
    FRotator Direction = Rot;
    UClass *SpawnClass = EmitterClass;
    ASNoiseEmitter *Emitter =
        SpawnClass ? (ASNoiseEmitter *)GetLevel()->SpawnActor(SpawnClass, NAME_None, Origin,
                                                              Direction, 0, 0, 0, P, Instigator)
                   : 0;
    Emitter->LifeSpan = (FLOAT)Duration;
    Emitter->Owner = (ASPlayerController *)((APawn *)Owner)->Controller;
    if (HitActor && HitActor->IsA(ASBasicGamePlayObject::StaticClass())) {
        Emitter->SetBase(HitActor, GMath_UnitZ, 1);
        if (HitActor->bWorldGeometry) {
            HitActor->Attached.Insert(0, 1);
            HitActor->Attached(0) = Emitter;
        }
    }
    for (AController *C = Level->ControllerList; C; C = C->nextController) {
        if (C->bIsPlayer)
            C->CheckHearSound(Owner, 1, SoundEffect, FVector(1.0f, 100.0f, 1.0f), 100.0f, 1, 0);
    }
    eventLocalSystemMessage();
}

// Scaffolding for the link, not part of the unit.
typedef void (ASGadNoiseEmitter::*NoiseNative)(FFrame &Stack, RESULT_DECL);
void EscapeNative(NoiseNative);
void Driver_SpawnNoiseEmitter()
{
    EscapeNative(&ASGadNoiseEmitter::execSpawnNoiseEmitter);
}
