// w4_item_0011.cpp -- Versus AActor script setters and AController::CheckHearSound
// RVA 0x124ea0-0x12500d:
// - 0x124ea0: AActor::execSetStaticMesh
// - 0x124ee0: AActor::execSetDrawType
// - 0x124f20: AActor::execSetDrawScale3D
// - 0x124f70: AController::CheckHearSound
#include "../build.h"
#include "../../unreal_types.h"
#include "../core/name.h"
#include "../sound/sound_radius.h"
#include "../core/output_device.h"
#include "../math/core_math.h"
#include "../object/object.h"
#include "draw_type.h"
#include "actor_types.h"
#include "../core/qword.h"
#include "pawn.h"
#include "controller.h"
#include "../script/frame.h"
#include "../object/uclass.h"

#pragma pack(push, 4)



class UFunction;
class UStruct;
class UStaticMesh;
class USound;
class ULevel;
class ALevelInfo;

#define P_GET_BYTE(Var) BYTE Var = 0; Stack.Step(Stack.Object, &Var)
#define P_GET_OBJECT(Cls, Var) Cls *Var = 0; Stack.Step(Stack.Object, &Var)
#define P_GET_VECTOR(Var) FVector Var; Stack.Step(Stack.Object, &Var)
#define P_FINISH Stack.Code++

class FCollisionHash {
public:
    void AddActor(AActor *Actor);
};

void __stdcall FCollisionHash_RemoveActor(FCollisionHash *Hash, AActor *Actor);

class ULevel : public UObject {
public:
    BYTE unk_28[0x13c - 0x28];
    void *Model;
    BYTE unk_140[0x3a48 - 0x140];
    FCollisionHash *Hash;
    BYTE unk_3a4c[0x3a68 - 0x3a4c];
    BYTE ZoneDist[64 * 64];

    __declspec(noinline) UBOOL CheckSoundOcclusion(const FVector &Start, const FVector &End,
                                                   AActor *SoundMaker, BYTE OcclusionType);
    UBOOL SingleLineCheck(void *Hit, AActor *SourceActor, const FVector &End,
                          const FVector &Start, DWORD TraceFlags, void *Extent);
};

// AActor::execSetStaticMesh (RVA 0x124ea0)
void AActor::execSetStaticMesh(FFrame &Stack, RESULT_DECL)
{
    P_GET_OBJECT(UStaticMesh, NewStaticMesh);
    P_FINISH;
    SetStaticMesh(NewStaticMesh);
}

// AActor::execSetDrawType (RVA 0x124ee0)
void AActor::execSetDrawType(FFrame &Stack, RESULT_DECL)
{
    P_GET_BYTE(NewDrawType);
    P_FINISH;
    SetDrawType((EDrawType)NewDrawType);
}

// AActor::execSetDrawScale3D (RVA 0x124f20)
void AActor::execSetDrawScale3D(FFrame &Stack, RESULT_DECL)
{
    P_GET_VECTOR(NewScale3D);
    P_FINISH;
    SetDrawScale3D(NewScale3D);
}

// AController::CheckHearSound (RVA 0x124f70, vtable 0x306808 slot 78)
void AController::CheckHearSound(AActor *SoundMaker, INT Id, USound *S,
                                 const FVector &Parameters, FLOAT Radius,
                                 UBOOL bAttenuate, UBOOL bUnused)
{
    if (Pawn && IsProbing(NAME_AIHearSound) && CanHearSound(Pawn->Location, SoundMaker, Radius))
        eventAIHearSound(SoundMaker, Id, S, Pawn->Location, Parameters, bAttenuate);
}

#pragma pack(pop)

// ---------------------------------------------------------------------------
// Scaffolding for the link, not part of the unit.

void Escape(void *);
void UnnamedUse(AActor *Actor, INT Index);
FBox *UnnamedBox(AActor *Actor, FBox *Out);
FBox *UnnamedExpand(FBox *In, FBox *Out, FLOAT By);
void UnnamedInsert(FCollisionHash *Hash, AActor *Actor, INT X);

__declspec(noinline) void FCollisionHash::AddActor(AActor *Actor)
{
    FBox Tmp, Tmp2;
    if (!Actor || Actor->bPendingDelete)
        return;
    if (Actor->RenderRevision > 0)
        FCollisionHash_RemoveActor(this, Actor);
    Actor->OctreeBox = *UnnamedBox(Actor, &Tmp);
    Actor->OctreeBox = *UnnamedExpand(&Actor->OctreeBox, &Tmp2, 4.2f);
    for (INT i = 0; i < Actor->Leaves.Num(); i++)
        UnnamedInsert(this, Actor, Actor->Leaves(i));
}

__declspec(noinline) void AActor::ClearRenderData()
{
    RenderRevision++;
    if (AntiPortal)
        for (INT i = 0; i < Leaves.Num(); i++)
            UnnamedUse(this, Leaves(i));
}

__declspec(noinline) void AActor::SetStaticMesh(UStaticMesh *NewStaticMesh)
{
    if (bCollideActors && XLevel->Hash)
        FCollisionHash_RemoveActor(XLevel->Hash, this);
    StaticMesh = NewStaticMesh;
    if (bCollideActors && XLevel->Hash)
        XLevel->Hash->AddActor(this);
    bNetDirty = 1;
    ClearRenderData();
}

__declspec(noinline) void AActor::SetDrawType(EDrawType NewDrawType)
{
    if (bCollideActors && XLevel->Hash)
        FCollisionHash_RemoveActor(XLevel->Hash, this);
    DrawType = (BYTE)NewDrawType;
    if (bCollideActors && XLevel->Hash)
        XLevel->Hash->AddActor(this);
    bNetDirty = 1;
}

__declspec(noinline) void AActor::SetDrawScale3D(FVector NewScale3D)
{
    if (bCollideActors && XLevel->Hash)
        FCollisionHash_RemoveActor(XLevel->Hash, this);
    DrawScale3D = NewScale3D;
    if (bCollideActors && XLevel->Hash)
        XLevel->Hash->AddActor(this);
    bNetDirty = 1;
}

extern UClass *GPawnStaticClass;
extern void *GZeroExtent;
BYTE ModelFastLineCheck(void *Model, const FVector &Start, const FVector &End);
FPointRegion *PointRegionQuery(void *Model, FPointRegion *Out, ALevelInfo *Level,
                               const FVector *Pos);
extern DOUBLE GSoundAttenBase;
DOUBLE appPow(DOUBLE X, DOUBLE Y);

UBOOL ULevel::CheckSoundOcclusion(const FVector &Start, const FVector &End,
                                  AActor *SoundMaker, BYTE OcclusionType)
{
    BYTE Hit[0x38];
    switch (OcclusionType) {
    case 0:
    case 2:
        return ModelFastLineCheck(Model, Start, End);
    case 3:
        return SingleLineCheck(Hit, SoundMaker, Start, End, 0x286, GZeroExtent);
    default:
        return 1;
    }
}

__declspec(noinline) UBOOL AController::CanHearSound(const FVector &HearSource, AActor *SoundMaker, FLOAT Radius)
{
    if (!XLevel->CheckSoundOcclusion(SoundMaker->Location, HearSource, SoundMaker,
                                     SoundMaker->SoundOcclusion)) {
        FPointRegion R1, R2;
        PointRegionQuery(XLevel->Model, &R1, Level, &HearSource);
        PointRegionQuery(XLevel->Model, &R2, Level, &SoundMaker->Location);
        AActor *A = 0;
        for (UClass *C = SoundMaker->Class; C; C = C->GetSuperClass()) {
            if (C == GPawnStaticClass) {
                A = SoundMaker;
                break;
            }
        }
        if (!R2.ZoneNumber && A) {
            FVector Alt = SoundMaker->Location;
            FPointRegion R3;
            PointRegionQuery(XLevel->Model, &R3, Level, &Alt);
            R2 = R3;
        }
        INT Dist = XLevel->ZoneDist[(R1.ZoneNumber << 6) + R2.ZoneNumber];
        Radius *= (FLOAT)appPow(GSoundAttenBase, (DOUBLE)(Dist * Dist));
    }
    FLOAT dx = HearSource.X - SoundMaker->Location.X;
    FLOAT dy = HearSource.Y - SoundMaker->Location.Y;
    FLOAT dz = HearSource.Z - SoundMaker->Location.Z;
    FLOAT MaxDist = GSoundRadiusScale * Radius;
    return (dx * dx + dy * dy + dz * dz) < (MaxDist * MaxDist);
}

__declspec(noinline) void AController::eventAIHearSound(AActor *Actor, INT Id, USound *S, FVector SoundLocation,
                                   FVector Parameters, UBOOL Attenuate)
{
    struct AController_eventAIHearSound_Parms {
        AActor *Actor;
        INT Id;
        USound *S;
        FVector SoundLocation;
        FVector Parameters;
        UBOOL Attenuate;
    } Parms;
    if (StateFrame
        && !(StateFrame->ProbeMask & ((QWORD)1 << (NAME_AIHearSound - NAME_ProbeFirst))))
        return;
    Parms.Actor = Actor;
    Parms.Id = Id;
    Parms.S = S;
    Parms.SoundLocation = SoundLocation;
    Parms.Parameters = Parameters;
    Parms.Attenuate = Attenuate;
    ProcessEvent(FindFunctionChecked(NAME_AIHearSound), &Parms);
}

void Driver_124ea0(AActor *A, AActor *B, UStaticMesh *M)
{
    Native Fn = (Native)&AActor::execSetStaticMesh;
    Escape(&Fn);
    Escape(GNatives);
    A->SetStaticMesh(M);
    B->SetStaticMesh(M);
}

void Driver_124ee0(AActor *A, AActor *B, EDrawType D)
{
    Native Fn = (Native)&AActor::execSetDrawType;
    Escape(&Fn);
    Escape(GNatives);
    A->SetDrawType(D);
    B->SetDrawType(D);
}

void Driver_124f20(AActor *A, AActor *B, FVector V)
{
    Native Fn = (Native)&AActor::execSetDrawScale3D;
    Escape(&Fn);
    Escape(GNatives);
    A->SetDrawScale3D(V);
    B->SetDrawScale3D(V);
}

#pragma inline_depth(0)
void Keep_CheckHearSound(AController *Object, AActor *SoundMaker, INT Id, USound *Sound, const FVector &Parameters, FLOAT Radius, UBOOL bAttenuate, UBOOL bUnused)
{
    Object->AController::CheckHearSound(SoundMaker, Id, Sound, Parameters, Radius, bAttenuate, bUnused);
}
#pragma inline_depth()

void Driver_124f70(AController *C, AActor *Maker, INT Id, USound *S,
                   const FVector &Params, FLOAT Radius, UBOOL bAtt, UBOOL bUn)
{
    Escape((void *)&Keep_CheckHearSound);
    Escape((void *)(INT)C->CanHearSound(Params, Maker, Radius));
}
