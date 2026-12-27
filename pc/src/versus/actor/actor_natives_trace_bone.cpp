// Work item 0012: Versus RVA 0x1251b0-0x125636, 3 functions, 1145 bytes.
//   0x1251b0 APlayerController::CheckHearSound
//   0x125270 AActor::execTraceBone
//   0x125590 AActor::execGetRainVolume
// Built with VC7.0 /GL and linked with /LTCG (/O2 /Gy).

#include "../build.h"
#include "../../unreal_types.h"
#include "../core/name.h"
#include "../object/property_globals.h"
#include "../math/core_math.h"
#include "../object/field.h"
#include "../core/containers.h"
#include "../level/primitive.h"
#include "volume.h"
#include "../game/player/splayer_controller.h"
#include "../script/frame.h"
#include "../object/uclass.h"


class UProperty;
class UMaterial;
class USound;
class UFunction;
class UERainPrimitive;
class ULevel;

// UObject::IsA
inline UBOOL UObject::IsA(UClass *SomeBase) const
{
    for (UField *TempClass = Class; TempClass; TempClass = TempClass->SuperField)
        if (TempClass == SomeBase)
            return 1;
    return 0;
}

template <class T> inline T *Cast(UObject *Src)
{
    return Src && Src->IsA(T::StaticClass()) ? (T *)Src : 0;
}

struct FBspNode {
    BYTE unk_00[0x2c];
    INT iSurf;         // 0x2c
    BYTE unk_30[0x2c]; // total 0x5c
};

struct FBspSurf {
    BYTE unk_00[0x14];
    DWORD PolyFlags;   // 0x14
    BYTE unk_18[0x14]; // total 0x2c
};

class UModel : public UPrimitive {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    class UPolys *Polys;    // 0x50
    TArray<FBspNode> Nodes; // 0x54
    BYTE unk_60[0x34];
    TArray<FBspSurf> Surfs; // 0x94
};

struct FCheckResult {
    FCheckResult *Next;
    AActor *Actor;
    FVector Location;
    FVector Normal;
    UPrimitive *Primitive;
    FLOAT Time;
    INT Item;
    UMaterial *Material;
    FName BoneName;
    INT unk_34;
};

#define P_GET_UBOOL(var) \
    UBOOL var = 0; Stack.Step(Stack.Object, &var);
#define P_GET_UBOOL_REF(var) \
    UBOOL var##T = 0; GPropAddr = 0; Stack.Step(Stack.Object, &var##T); \
    if (GPropObject) GPropObject->NetDirty(GProperty); \
    UBOOL *var = GPropAddr ? (UBOOL *)GPropAddr : &var##T;
#define P_GET_NAME_REF(var) \
    FName var##T(0); GPropAddr = 0; Stack.Step(Stack.Object, &var##T); \
    if (GPropObject) GPropObject->NetDirty(GProperty); \
    FName *var = GPropAddr ? (FName *)GPropAddr : &var##T;
#define P_GET_VECTOR(var) \
    FVector var; Stack.Step(Stack.Object, &var);
#define P_GET_VECTOR_OPTX(var, def) \
    FVector var = def; Stack.Step(Stack.Object, &var);
#define P_GET_VECTOR_REF(var) \
    FVector var##T; GPropAddr = 0; Stack.Step(Stack.Object, &var##T); \
    if (GPropObject) GPropObject->NetDirty(GProperty); \
    FVector *var = GPropAddr ? (FVector *)GPropAddr : &var##T;
#define P_GET_OBJECT_REF(cls, var) \
    cls *var##T = 0; GPropAddr = 0; Stack.Step(Stack.Object, &var##T); \
    if (GPropObject) GPropObject->NetDirty(GProperty); \
    cls **var = GPropAddr ? (cls **)GPropAddr : &var##T;
#define P_FINISH Stack.Code++;

class ULevel {
public:
    BYTE unk_0000[0x4a68];
    TArray<AERainVolume *> RainVolumes; // 0x4a68
};

class UERainPrimitive : public UPrimitive {
public:
    AERainVolume *Volume; // 0x50
    bool PointInside(const FVector &Point);
};

// APlayerController::CheckHearSound (RVA 0x1251b0)
// Updates the view target, tests whether the sound is audible, and forwards to ClientHearSound.
void APlayerController::CheckHearSound(AActor *SoundMaker, INT Id, USound *Sound,
                                        const FVector &Parameters, FLOAT Radius,
                                        UBOOL Attenuate, UBOOL Occluded)
{
    FVector SoundLocation = SoundMaker->Location;
    GetViewTarget();
    if (CanHearSound(ViewTarget->Location, SoundMaker, Radius) || !Attenuate) {
        eventClientHearSound(
            SoundMaker,
            Id,
            Sound,
            SoundLocation,
            Parameters * FVector(1000.f, 1.f, 1000.f),
            Attenuate,
            Occluded);
    }
}

// AActor::execTraceBone (RVA 0x125270)
// Script native wrapper around AActor::TraceBone.
void AActor::execTraceBone(FFrame &Stack, RESULT_DECL)
{
    P_GET_UBOOL_REF(bHitFlag);
    P_GET_NAME_REF(HitBone);
    P_GET_VECTOR_REF(HitLocation);
    P_GET_VECTOR_REF(HitNormal);
    P_GET_VECTOR(TraceEnd);
    P_GET_VECTOR_OPTX(TraceStart, Location);
    P_GET_OBJECT_REF(UMaterial, HitMaterial);
    P_GET_UBOOL(bTraceActors);
    P_FINISH;

    FCheckResult Hit;
    Hit = TraceBone(TraceEnd, TraceStart, bTraceActors != 0, HitMaterial != 0);
    *(AActor **)Result = Hit.Actor;
    *HitLocation = Hit.Location;
    *HitNormal = Hit.Normal;
    *HitBone = Hit.BoneName;

    UModel *Model = Cast<UModel>(Hit.Primitive);
    if (Model && (Model->Surfs(Model->Nodes(Hit.Item).iSurf).PolyFlags & 0x80))
        *bHitFlag = 1;
    else
        *bHitFlag = 0;

    if (HitMaterial)
        *HitMaterial = Hit.Material;
}

// AActor::execGetRainVolume (RVA 0x125590)
// Returns the first AERainVolume in XLevel->RainVolumes containing Point, or NULL.
void AActor::execGetRainVolume(FFrame &Stack, RESULT_DECL)
{
    P_GET_VECTOR(Point);
    P_FINISH;

    INT Num = XLevel->RainVolumes.Num();
    for (INT i = 0; i < Num; i++) {
        if (XLevel->RainVolumes(i) &&
            ((UERainPrimitive *)XLevel->RainVolumes(i)->GetPrimitive())->PointInside(Point)) {
            *(AERainVolume **)Result = XLevel->RainVolumes(i);
            return;
        }
    }
    *(AERainVolume **)Result = 0;
}

// ---------------------------------------------------------------------------
// Scaffolding for the link, not part of the unit.
// Stand-ins for LTCG callees in other objects so the linker assigns them
// retail's register conventions, plus root drivers for try_ltcg.py.
// ---------------------------------------------------------------------------

UBOOL FPointBoxIntersection(const FVector &Point, const FBox &Box);
__declspec(noinline) bool UERainPrimitive::PointInside(const FVector &Point)
{
    FVector Local = Volume->WorldToLocal().TransformFVector(Point);
    return FPointBoxIntersection(Local, GetRenderBoundingBox(0)) ? true : false;
}

extern INT GTraceCheckHelper(AActor *Self, DWORD Flags, FVector End,
                             FVector Start, FCheckResult &Hit);
extern INT GTraceCheckHelper2(INT A, INT B, INT C, INT D, bool *GetMat);
extern INT GLoopN;
extern FCheckResult GHitCopy;
__declspec(noinline) FCheckResult AActor::TraceBone(FVector TraceEnd, FVector TraceStart,
                                                    bool bTraceActors, bool bGetMaterial)
{
    DWORD TraceFlags = bTraceActors ? 0x60097 : 0x40097;
    if (bGetMaterial)
        TraceFlags |= 0x1000;
    FCheckResult Hit;
    INT A = 1, B = 2, C = 3, D = 4;
    for (INT i = 0; i < GLoopN; i++) {
        A += GTraceCheckHelper2(A, B, C, D, &bGetMaterial);
        B += GTraceCheckHelper2(B, C, D, A, &bGetMaterial);
        C += GTraceCheckHelper2(C, D, A, B, &bGetMaterial);
        D += GTraceCheckHelper2(D, A, B, C, &bGetMaterial);
        GTraceCheckHelper(this, TraceFlags, TraceEnd, TraceStart, Hit);
        GHitCopy = Hit;
    }
    Hit.Item = A + B + C + D;
    return Hit;
}

extern UBOOL GHearHelper1(FVector *Loc, AActor *Maker, ULevel *Lvl);
extern INT GHearHelper2(ULevel *Level, FVector *Loc);
extern UBOOL GHearHelper3(AActor *Maker, ULevel *Lvl, FVector *ViewLoc, FLOAT Radius);
__declspec(noinline) UBOOL AController::CanHearSound(const FVector &ViewLocation, AActor *SoundMaker,
                                                         FLOAT Radius)
{
    FVector *MakerLoc = &SoundMaker->Location;
    if (GHearHelper1(MakerLoc, SoundMaker, XLevel))
        return 1;
    while (GHearHelper2(XLevel, MakerLoc))
        GHearHelper2(XLevel, MakerLoc);
    return GHearHelper3(SoundMaker, XLevel, (FVector *)&ViewLocation, Radius);
}

__declspec(noinline) void APlayerController::eventClientHearSound(AActor *Actor, INT Id, USound *S, FVector SoundLocation, FVector Parameters, UBOOL Attenuate, INT Occluded)
{
    struct FClientHearSoundParms {
        AActor *Actor;
        INT Id;
        USound *S;
        FVector SoundLocation;
        FVector Parameters;
        UBOOL Attenuate;
        INT Occluded;
    } Parms;
    Parms.Actor = Actor;
    Parms.Id = Id;
    Parms.S = S;
    Parms.SoundLocation = SoundLocation;
    Parms.Parameters = Parameters;
    Parms.Attenuate = Attenuate;
    Parms.Occluded = Occluded;
    ProcessEvent(FindFunctionChecked(FName(NAME_ClientHearSound)), &Parms);
}

inline void *operator new(unsigned int, void *Mem) { return Mem; }
ASPlayerController::ASPlayerController() {}

void Driver_1251b0(void *P)
{
    new(P) ASPlayerController;
}

void Driver_125270(void *Out)
{
    *(void (AActor::**)(FFrame &, RESULT_DECL))Out = &AActor::execTraceBone;
}

void Driver_125590(void *Out)
{
    *(void (AActor::**)(FFrame &, RESULT_DECL))Out = &AActor::execGetRainVolume;
}
