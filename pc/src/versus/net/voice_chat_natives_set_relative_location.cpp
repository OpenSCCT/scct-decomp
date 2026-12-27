// Work item 0026: Versus RVA 0x126bf0-0x1270d9
// APlayerController::execSetVoiceChatQuality, AActor::execMove,
// AActor::execSetLocation, AActor::execSetRelativeLocation, AActor::execSetRotation.

#include "../build.h"
#include "../../unreal_types.h"
#include "../core/unknown.h"
#include "../core/name.h"
#include "../core/output_device.h"
#include "../math/core_math.h"
#include "../object/field.h"
#include "../core/containers.h"
#include "../sound/audio_subsystem.h"
#include "../actor/replication_info.h"
#include "../actor/controller.h"
#include "../object/uclass.h"
#include "../script/frame.h"

#define NULL 0
#define INDEX_NONE -1

struct FGuid;
class UFunction;
class UStruct;
class UPrimitive;
class UMaterial;

inline UBOOL UObject::IsA(UClass *SomeBase) const
{
    for (UClass *TempClass = Class; TempClass; TempClass = (UClass *)TempClass->SuperField)
        if (TempClass == SomeBase)
            return 1;
    return SomeBase == NULL;
}

template<class T> inline T *Cast(UObject *Src)
{
    return Src && Src->IsA(T::StaticClass()) ? (T *)Src : NULL;
}

#define P_GET_BYTE(Var) BYTE Var = 0; Stack.Step(Stack.Object, &Var)
#define P_GET_VECTOR(Var) FVector Var; Stack.Step(Stack.Object, &Var)
#define P_GET_ROTATOR(Var) FRotator Var; Stack.Step(Stack.Object, &Var)
#define P_FINISH Stack.Code++

struct FIteratorList {
    FIteratorList *Next;

    FIteratorList() {}
    FIteratorList(FIteratorList *InNext) : Next(InNext) {}
};

struct FIteratorActorList : public FIteratorList {
    AActor *Actor;

    FIteratorActorList() {}
    FIteratorActorList(FIteratorActorList *InNext, AActor *InActor)
        : FIteratorList(InNext), Actor(InActor) {}
};

struct FCheckResult : public FIteratorActorList {
    FVector     Location;
    FVector     Normal;
    UPrimitive *Primitive;
    FLOAT       Time;
    INT         Item;
    UMaterial  *Material;
    INT         unk_30;
    INT         unk_34;

    FCheckResult(FLOAT InTime, FCheckResult *InNext = NULL)
        : FIteratorActorList(InNext, NULL),
          Location(GMath_Zero),
          Normal(GMath_Zero),
          Primitive(NULL),
          Time(InTime),
          Item(INDEX_NONE),
          Material(NULL),
          unk_34(0)
    {}
};

class UEngine : public UObject {
public:
    BYTE             unk_28[0x0c];
    UAudioSubsystem *Audio;
};

class ULevel : public UObject {
public:
    BYTE             unk_28[0x44];
    TArray<AActor *> Actors;
    BYTE             unk_78[0x78];
    UEngine         *Engine;

    UBOOL MoveActor(AActor *Actor, const FVector &Delta, const FRotator &NewRotation,
                    FCheckResult &Hit, UBOOL Test = 0, UBOOL IgnorePawns = 0,
                    UBOOL bIgnoreBases = 0, UBOOL bNoFail = 0, UBOOL Extra = 0);
    UBOOL FarMoveActor(AActor *Actor, const FVector &DestLocation, UBOOL test = 0,
                       UBOOL bNoCheck = 0, UBOOL bAttachedMove = 0);
};

struct APlayerController_eventClientSetVoiceChatQuality_Parms {
    BYTE Quality;
};

struct APlayerController_eventServerSetVoiceChatQuality_Parms {
    BYTE Quality;
};

inline void APlayerController::eventClientSetGameVoiceChatQuality(BYTE Quality)
{
    APlayerController_eventClientSetVoiceChatQuality_Parms Parms;
    Parms.Quality = Quality;
    ProcessEvent(FindFunctionChecked(NAME_ClientSetGameVoiceChatQuality), &Parms);
}

inline void APlayerController::eventServerSetVoiceChatQuality(BYTE Quality)
{
    APlayerController_eventServerSetVoiceChatQuality_Parms Parms;
    Parms.Quality = Quality;
    ProcessEvent(FindFunctionChecked(NAME_ServerSetVoiceChatQuality), &Parms);
}

// APlayerController::execSetVoiceChatQuality (RVA 0x126bf0)
void APlayerController::execSetVoiceChatQuality(FFrame &Stack, RESULT_DECL)
{
    P_GET_BYTE(Quality);
    P_FINISH;

    if (PlayerReplicationInfo && PlayerReplicationInfo->bIAmServer)
    {
        if (PlayerReplicationInfo->voiceChatQuality != Quality)
        {
            GameReplicationInfo->voiceChatQuality = Quality;
            PlayerReplicationInfo->voiceChatQuality = Quality;

            for (INT i = 0; i < XLevel->Actors.Num(); i++)
            {
                APlayerController *PC = Cast<APlayerController>(XLevel->Actors(i));
                if (PC != this)
                    PC->eventClientSetGameVoiceChatQuality(Quality);
            }
        }
    }
    else
    {
        if (GameReplicationInfo && GameReplicationInfo->voiceChatQuality < Quality)
            Quality = GameReplicationInfo->voiceChatQuality;

        if (PlayerReplicationInfo && PlayerReplicationInfo->voiceChatQuality != Quality)
            eventServerSetVoiceChatQuality(Quality);
    }

    UAudioSubsystem *Audio = XLevel->Engine->Audio;
    if (Audio)
        Audio->SetVoiceChatQuality(Quality);
}

// AActor::execMove (RVA 0x126d60)
void AActor::execMove(FFrame &Stack, RESULT_DECL)
{
    P_GET_VECTOR(Delta);
    P_FINISH;

    FCheckResult Hit(1.f);
    *(UBOOL *)Result = GetLevel()->MoveActor(this, Delta, Rotation, Hit);
}

// AActor::execSetLocation (RVA 0x126e10)
void AActor::execSetLocation(FFrame &Stack, RESULT_DECL)
{
    P_GET_VECTOR(NewLocation);
    P_FINISH;

    *(UBOOL *)Result = GetLevel()->FarMoveActor(this, NewLocation);
}

// AActor::execSetRelativeLocation (RVA 0x126e70)
void AActor::execSetRelativeLocation(FFrame &Stack, RESULT_DECL)
{
    P_GET_VECTOR(NewLocation);
    P_FINISH;

    if (AttachmentBone != NAME_None)
    {
        RelativeLocation = NewLocation;
        *(UBOOL *)Result = 1;
        return;
    }

    if (Base)
    {
        FCoords C = GMath.UnitCoords / Base->Rotation;
        NewLocation = Base->Location + NewLocation.X * C.XAxis + NewLocation.Y * C.YAxis + NewLocation.Z * C.ZAxis;
        *(UBOOL *)Result = GetLevel()->FarMoveActor(this, NewLocation, 0, 0, 1);
        if (Base)
            RelativeLocation = Location - Base->Location;
    }
}

// AActor::execSetRotation (RVA 0x127030)
void AActor::execSetRotation(FFrame &Stack, RESULT_DECL)
{
    P_GET_ROTATOR(NewRotation);
    P_FINISH;

    FCheckResult Hit(1.f);
    *(UBOOL *)Result = GetLevel()->MoveActor(this, GMath_Zero, NewRotation, Hit);
}
