// w4_item_0028.cpp -- Versus AActor script natives: execTrace, execFastTrace, execSpawn, execDestroy

#include "../build.h"
#include "../../unreal_types.h"
#include "../core/unknown.h"
#include "../core/name.h"
#include "../core/output_device.h"
#include "../object/property_globals.h"
#include "../math/core_math.h"
#include "../object/field.h"
#include "pawn.h"
#include "controller.h"
#include "../object/uclass.h"
#include "../script/frame.h"

#define DECLARE_NATIVE(Name) void Name(struct FFrame &Stack, RESULT_DECL);

struct FGuid;
class UProperty;
class UMaterial;
class UPrimitive;
class ULevel;

inline UBOOL UObject::IsA(UClass *SomeBase) const
{
    for (UClass *TempClass = Class; TempClass; TempClass = TempClass->GetSuperClass())
        if (TempClass == SomeBase)
            return 1;
    return SomeBase == 0;
}

#define P_GET_UBOOL(Var) DWORD Var = 0; Stack.Step(Stack.Object, &Var)
#define P_GET_UBOOL_OPTX(Var, Def) DWORD Var = Def; Stack.Step(Stack.Object, &Var)
#define P_GET_OBJECT(Cls, Var) Cls *Var = 0; Stack.Step(Stack.Object, &Var)
#define P_GET_NAME(Var) FName Var = NAME_None; Stack.Step(Stack.Object, &Var)
#define P_GET_VECTOR(Var) FVector Var; Stack.Step(Stack.Object, &Var)
#define P_GET_VECTOR_OPTX(Var, Def) FVector Var = Def; Stack.Step(Stack.Object, &Var)
#define P_GET_ROTATOR_OPTX(Var, Def) FRotator Var = Def; Stack.Step(Stack.Object, &Var)

#define P_GET_VECTOR_REF(Var) \
    FVector Var##T; GPropAddr = 0; Stack.Step(Stack.Object, &Var##T); \
    if (GPropObject) GPropObject->NetDirty(GProperty); \
    FVector *Var = GPropAddr ? (FVector *)GPropAddr : &Var##T

#define P_GET_OBJECT_REF(Cls, Var) \
    Cls *Var##T = 0; GPropAddr = 0; Stack.Step(Stack.Object, &Var##T); \
    if (GPropObject) GPropObject->NetDirty(GProperty); \
    Cls **Var = GPropAddr ? (Cls **)GPropAddr : &Var##T

#define P_GET_INT_REF(Var) \
    INT Var##T = 0; GPropAddr = 0; Stack.Step(Stack.Object, &Var##T); \
    if (GPropObject) GPropObject->NetDirty(GProperty); \
    INT *Var = GPropAddr ? (INT *)GPropAddr : &Var##T

#define P_FINISH Stack.Code++

enum ETraceFlags {
    TRACE_World          = 0x00086,
    TRACE_AllColliding   = 0x000bf,
    TRACE_StopAtFirstHit = 0x00200,
    TRACE_Material       = 0x01000,
    TRACE_Flag80000      = 0x80000
};

struct FCheckResult {
    FCheckResult *Next;
    AActor       *Actor;
    FVector       Location;
    FVector       Normal;
    UPrimitive   *Primitive;
    FLOAT         Time;
    INT           Item;
    UMaterial    *Material;
    INT           HitInfo;      // neutral name; exact script out-param name not yet recovered
    BYTE          unk_34[0x4];

    FCheckResult(FLOAT InTime, FCheckResult *InNext = 0)
        : Next(InNext), Actor(0), Location(GMath_Zero), Normal(GMath_Zero),
          Primitive(0), Time(InTime), Item(0), Material(0) {}
};

class ULevel {
public:
    UBOOL SingleLineCheck(FCheckResult &Hit, AActor *SourceActor, const FVector &End,
                          const FVector &Start, DWORD TraceFlags,
                          const FVector &Extent = GMath_Zero);
    AActor *SpawnActor(UClass *Class, FName InName, const FVector &Location,
                       const FRotator &Rotation, AActor *Template, UBOOL bNoCollisionFail,
                       UBOOL bRemoteOwned, AActor *Owner, APawn *Instigator);
    UBOOL DestroyActor(AActor *Actor, UBOOL bNetForce = 0);
};

// AActor::execTrace (RVA 0x127450)
void AActor::execTrace(FFrame &Stack, RESULT_DECL)
{
    P_GET_VECTOR_REF(HitLocation);
    P_GET_VECTOR_REF(HitNormal);
    P_GET_VECTOR(TraceEnd);
    P_GET_VECTOR_OPTX(TraceStart, Location);
    P_GET_UBOOL_OPTX(bTraceActors, bCollideActors);
    P_GET_VECTOR_OPTX(Extent, GMath_Zero);
    P_GET_OBJECT_REF(UMaterial, Material);
    P_GET_INT_REF(HitInfo);
    P_FINISH;

    FCheckResult Hit(1.0f);

    DWORD TraceFlags = bTraceActors ? TRACE_AllColliding : TRACE_World;
    if (Material)
        TraceFlags |= TRACE_Material;
    TraceFlags |= TRACE_Flag80000;

    AActor *SourceActor = this;
    if (IsA(AController::StaticClass()) && ((AController *)this)->Pawn)
        SourceActor = ((AController *)this)->Pawn;

    GetLevel()->SingleLineCheck(Hit, SourceActor, TraceEnd, TraceStart, TraceFlags, Extent);
    *(AActor **)Result = Hit.Actor;
    *HitLocation = Hit.Location;
    *HitNormal = Hit.Normal;
    *HitInfo = Hit.HitInfo;
    if (Material)
        *Material = Hit.Material;
}

// AActor::execFastTrace (RVA 0x127750)
void AActor::execFastTrace(FFrame &Stack, RESULT_DECL)
{
    P_GET_VECTOR(TraceEnd);
    P_GET_VECTOR_OPTX(TraceStart, Location);
    P_FINISH;

    FCheckResult Hit(1.0f);
    GetLevel()->SingleLineCheck(Hit, this, TraceEnd, TraceStart, TRACE_World | TRACE_StopAtFirstHit, GMath_Zero);
    *(DWORD *)Result = (Hit.Actor == 0);
}

// AActor::execSpawn (RVA 0x127800)
void AActor::execSpawn(FFrame &Stack, RESULT_DECL)
{
    P_GET_OBJECT(UClass, SpawnClass);
    P_GET_OBJECT(AActor, SpawnOwner);
    P_GET_NAME(SpawnName);
    P_GET_VECTOR_OPTX(SpawnLocation, Location);
    P_GET_ROTATOR_OPTX(SpawnRotation, Rotation);
    P_GET_UBOOL(bNoCollisionFail);
    P_FINISH;

    AActor *Spawned = SpawnClass
        ? GetLevel()->SpawnActor(SpawnClass, NAME_None, SpawnLocation, SpawnRotation, 0,
                                 bNoCollisionFail, 0, SpawnOwner, Instigator)
        : 0;
    if (Spawned && SpawnName != NAME_None)
        Spawned->Tag = SpawnName;
    *(AActor **)Result = Spawned;
}

// AActor::execDestroy (RVA 0x127980)
void AActor::execDestroy(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    *(DWORD *)Result = GetLevel()->DestroyActor(this, 0);
}

// Scaffolding for the LTCG link (not part of the unit).
extern int GScaffoldingSink;
extern float GScaffoldingFloat;
void Escape(void *);
INT ExternalLineCheck(ULevel *, AActor *, const FVector &, const FVector &, DWORD, const FVector &);
void ExternalDestroy(ULevel *, AActor *, UBOOL);
AActor *ExternalSpawn(ULevel *, FName, const FRotator &, UBOOL, UBOOL, AActor *, APawn *);

__declspec(noinline) UBOOL ULevel::SingleLineCheck(FCheckResult &Hit, AActor *SourceActor,
                                                   const FVector &End, const FVector &Start,
                                                   DWORD TraceFlags, const FVector &Extent)
{
    INT R = ExternalLineCheck(this, SourceActor, End, Start, TraceFlags, Extent);
    if (R)
    {
        Hit.Actor = SourceActor;
        Hit.Location = End;
        Hit.Normal = Start;
        Hit.Material = (UMaterial *)R;
        Hit.HitInfo = R;
    }
    return R;
}

__declspec(noinline) UBOOL ULevel::DestroyActor(AActor *Actor, UBOOL bNetForce)
{
    Escape(&Actor);
    Escape(&bNetForce);
    ExternalDestroy(this, Actor, bNetForce);
    return GScaffoldingSink;
}

__declspec(noinline) AActor *ULevel::SpawnActor(UClass *Class, FName InName,
                                                const FVector &Location, const FRotator &Rotation,
                                                AActor *Template, UBOOL bNoCollisionFail,
                                                UBOOL bRemoteOwned, AActor *Owner, APawn *Instigator)
{
    if (Template)
        GScaffoldingSink = Template->Index;
    if (Class)
        GScaffoldingSink = Class->Index;
    GScaffoldingFloat = Location.X;
    return ExternalSpawn(this, InName, Rotation, bNoCollisionFail, bRemoteOwned, Owner, Instigator);
}

void Driver_127450(AActor *A, FFrame &Stack, void *const Result, ULevel *L,
                   FCheckResult &H, AActor *S, const FVector &E, const FVector &St, DWORD F, const FVector &Ex)
{
    void (AActor::*ExecP)(FFrame &, void *const) = &AActor::execTrace;
    UBOOL (ULevel::*CheckP)(FCheckResult &, AActor *, const FVector &, const FVector &, DWORD, const FVector &)
        = &ULevel::SingleLineCheck;
    Escape(&ExecP);
    Escape(&CheckP);
    A->execTrace(Stack, Result);
    L->SingleLineCheck(H, S, E, St, F, Ex);
}

void Driver_127750(AActor *A, FFrame &Stack, void *const Result, ULevel *L,
                   FCheckResult &H, AActor *S, const FVector &E, const FVector &St, DWORD F, const FVector &Ex)
{
    void (AActor::*ExecP)(FFrame &, void *const) = &AActor::execFastTrace;
    UBOOL (ULevel::*CheckP)(FCheckResult &, AActor *, const FVector &, const FVector &, DWORD, const FVector &)
        = &ULevel::SingleLineCheck;
    Escape(&ExecP);
    Escape(&CheckP);
    A->execFastTrace(Stack, Result);
    L->SingleLineCheck(H, S, E, St, F, Ex);
}

void Driver_127800(AActor *A, FFrame &Stack, void *const Result, ULevel *L,
                   UClass *C, FName N, const FVector &Loc, const FRotator &Rot,
                   AActor *T, UBOOL bNCF, UBOOL bRO, AActor *O, APawn *I)
{
    void (AActor::*ExecP)(FFrame &, void *const) = &AActor::execSpawn;
    Escape(&ExecP);
    A->execSpawn(Stack, Result);
    L->SpawnActor(C, N, Loc, Rot, T, bNCF, bRO, O, I);
}

void Driver_127980(AActor *A, FFrame &Stack, void *const Result)
{
    void (AActor::*ExecP)(FFrame &, void *const) = &AActor::execDestroy;
    Escape(&ExecP);
    A->execDestroy(Stack, Result);
}
