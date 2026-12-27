// Work item 0098: AEmitter virtuals at RVA 0xae550-0xae8a4 (vtable AEmitter@308e80,
// slots 78, 79, 42 and 80). The unit was built with VC7.0 /GL and linked /LTCG:
// slots 78 and 79 call FRangeVector::GetRand, the collision-hash overlap query and
// FMemStack::FreeChunks with link-time register conventions, so they are checked
// with try_ltcg.py. Names marked "neutral" are not confirmed by symbols.
#include "../build.h"
#include "../../unreal_types.h"
#include "../core/name.h"
#include "../math/core_math.h"
#include "../actor/info.h"

extern "C" __declspec(dllimport) int __cdecl rand(void);
inline FLOAT appFrand() { return rand() * (1.0f / 32767.0f); }

inline FLOAT FRange::GetRand() const { return Max + (Min - Max) * appFrand(); }
// 0xaf050 (work item 0100); defined here so the LTCG link gives its callers the
// retail register convention (this in ESI, return slot in EDI).
FVector FRangeVector::GetRand() const
{
    return FVector(X.GetRand(), Y.GetRand(), Z.GetRand());
}

#include "../core/mem_mark.h"
#include "../core/output_device.h"
#include "../object/field.h"
#include "emitter.h"
#include "../actor/projectors.h"
#include "../object/uclass.h"
// 0x57830; defined here for its LTCG convention (this in EAX, argument in EDX).
void FMemStack::FreeChunks(FTaggedMemory *NewTopChunk)
{
    while (TopChunk != NewTopChunk) {
        FTaggedMemory *Released = TopChunk;
        TopChunk = TopChunk->Next;
        Released->Next = UnusedChunks;
        UnusedChunks = Released;
    }
    if (TopChunk) {
        Top = TopChunk->Data;
        End = Top + TopChunk->DataSize;
    } else {
        Top = 0;
        End = 0;
    }
}

inline UBOOL UObject::IsA(UClass *SomeBase) const
{
    for (UClass *TempClass = Class; TempClass; TempClass = (UClass *)TempClass->SuperField)
        if (TempClass == SomeBase)
            return 1;
    return 0;
}

class FOutputDevice;
extern UObject *GOuter_10c925b4;      // neutral: outer passed when the helper is created
extern UClass HelperClass_10cc1bf8;   // neutral: class of the emitter helper object
// 0x1d380: this build's object constructor (eight arguments, cdecl).
UObject *ConstructHelper_1d380(UClass *Class, UObject *Outer, FName Name, DWORD SetFlags, UObject *Template, FOutputDevice *Error, UObject *Root, INT Extra);
template<class T> inline T *ConstructObject(UClass *Class, UObject *Outer = GOuter_10c925b4, FName Name = NAME_None, DWORD SetFlags = 0, UObject *Template = 0, FOutputDevice *Error = GError, UObject *Root = 0, INT Extra = 0)
{
    return (T *)ConstructHelper_1d380(Class, Outer, Name, SetFlags, Template, Error, Root, Extra);
}
extern void (*GHelperInit_10cc1cfc)(UObject *);   // neutral: imported init hook

struct FCheckResult {
    FCheckResult *Next;
    AActor *Actor;
};
FBox MakeBox_81ad0(const FVector &A, const FVector &B);
extern INT HashConst_10c73c9c;
class FCollisionHashRoot;
void HashQuery_19360(FCollisionHashRoot *Root, void *Query, INT *Const);
// Collision hash whose overlap query is retail 0x11a0a0 (neutral name). Its body is
// an approximation, present only so the LTCG link gives the call the retail
// convention (this in EBX, Mem in EAX, vectors in ECX/EDX, three stack arguments).
class FCollisionHash_11a0a0 {
public:
    FCollisionHashRoot *Root;   // 0x00
    INT Tag;                    // 0x04
    FCheckResult *Result;       // 0x08
    FMemStack *Mem;             // 0x0c
    INT unk_10[3];
    FVector Location;           // 0x1c
    INT unk_28[9];
    FVector Extent;             // 0x4c
    DWORD TraceFlags;           // 0x58
    DWORD ExtraNodeFlags;       // 0x5c
    INT unk_60[2];
    FBox Box;                   // 0x68
    FCheckResult *ActorOverlapCheck(FMemStack &InMem, const FVector &InLocation, const FVector &InExtent, DWORD InTraceFlags, DWORD InExtraNodeFlags, UBOOL bFlag);
};
FCheckResult *FCollisionHash_11a0a0::ActorOverlapCheck(FMemStack &InMem, const FVector &InLocation, const FVector &InExtent, DWORD InTraceFlags, DWORD InExtraNodeFlags, UBOOL bFlag)
{
    Tag++;
    Mem = &InMem;
    Result = 0;
    Location = InLocation;
    Extent = InExtent;
    ExtraNodeFlags = InExtraNodeFlags;
    TraceFlags = InTraceFlags;
    if (bFlag)
        TraceFlags |= 0x200;
    Box = MakeBox_81ad0(Location - Extent, Location - Extent);
    HashQuery_19360(Root, this, &HashConst_10c73c9c);
    return Result;
}

struct ULevel_Like { char unk_0[0x3a48]; FCollisionHash_11a0a0 *Hash; };
struct ALevelInfo_Like { char unk_0[0x1a4]; ULevel_Like *XLevel; };

extern UClass TargetClass_10cc03e8;

// Actor type held in the emitter's element array (neutral name).
class AEmitterElement : public UObject {
public:
    BYTE unk_28[0x1e0 - 0x28];
    DWORD Pad1e0Bits : 8;
    DWORD bFlagA : 1;            // 0x1e1 bit 0 (neutral)
    DWORD bFlagB : 1;            // 0x1e1 bit 1 (neutral)
    DWORD bFlagC : 1;            // 0x1e1 bit 2 (neutral)
    BYTE unk_1e4[0x2d8 - 0x1e4];
    INT Field2d8;                // 0x2d8
    INT Field2dc;                // 0x2dc
    char unk_2e0[0x3dc - 0x2e0];
    INT Field3dc;                // 0x3dc
};

struct FHelperObject : public UObject { char unk_28[0x78 - 0x28]; INT Count; };

// 0xae550, vtable slot 78: create the helper once, then refresh the bounds.
void AEmitter::Initialize()
{
    if (!Initialized) {
        UObject *O = ConstructObject<UObject>(&HelperClass_10cc1bf8);
        if (O)
            GHelperInit_10cc1cfc(O);
        ParticleMaterial = (UParticleMaterial *)O;
        GlobalOffset = GlobalOffsetRange.GetRand();
        TimeTillReset = TimeTillResetRange.GetRand();
        Initialized = 1;
    }
    FBox &B = BoundingBox;
    B.Min = GMath_UnitX;
    B.Max = GMath_Zero;
}

// 0xae640, vtable slot 79: hand the helper to up to four overlapping target actors.
INT AEmitter::CheckForProjectors()
{
    INT Count = 0;
    FCollisionHash_11a0a0 *Hash = ((ALevelInfo_Like *)Level)->XLevel->Hash;
    if (Hash) {
        FMemMark Mark(GMem);
        for (FCheckResult *Hit = Hash->ActorOverlapCheck(GMem, Location, (BoundingBox.Max - BoundingBox.Min) * 0.5f, 0x4000, 0, 0); Hit; Hit = Hit->Next) {
            AProjector *A = (AProjector *)Hit->Actor;
            if (A && A->IsA(&TargetClass_10cc03e8) && A->bProjectParticles && (A->ProjectTag == NAME_None || Tag == A->ProjectTag)) {
                A->ProjectOnParticles(ParticleMaterial, Count);
                Count++;
            }
        }
        Mark.Pop();
    }
    ((FHelperObject *)ParticleMaterial)->Count = Count < 0 ? 0 : Count < 4 ? Count : 4;
    return ((FHelperObject *)ParticleMaterial)->Count;
}

// 0xae7a0, vtable slot 42: destroy the elements and the helper.
void AEmitter::PostScriptDestroyed()
{
    if (DeleteParticleEmitters) {
        for (INT i = 0; i < Emitters.Num(); i++) {
            delete (UObject *)Emitters(i);
            Emitters(i) = 0;
        }
        delete (UObject *)ParticleMaterial;
        ParticleMaterial = 0;
    }
}

// 0xae810, vtable slot 80: reset every element.
void AEmitter::VirtualSlot80()
{
    for (INT i = 0; i < Emitters.Num(); i++) {
        if (Emitters(i)) {
            ((AEmitterElement *)Emitters(i))->bFlagA = 0;
            ((AEmitterElement *)Emitters(i))->Field2dc = 0;
            ((AEmitterElement *)Emitters(i))->Field2d8 = 0;
            ((AEmitterElement *)Emitters(i))->bFlagC = 0;
            ((AEmitterElement *)Emitters(i))->bFlagB = 0;
            ((AEmitterElement *)Emitters(i))->Field3dc = 1;
        }
    }
    AutoReset = 0;
    AutoDestroy = 1;
}

// Scaffolding for the LTCG link, not part of the unit.
void Escape(void *);
void Driver_ae550(AEmitter *E, FRangeVector *R) { Escape(&GMath_UnitX); Escape(&GMath_Zero); E->Initialize(); FVector V = R->GetRand(); Escape(&V); }
void Driver_ae640(AEmitter *E) { Escape(&GMem); Escape(&FMemStack::UnusedChunks); Escape((void *)E->CheckForProjectors()); }
