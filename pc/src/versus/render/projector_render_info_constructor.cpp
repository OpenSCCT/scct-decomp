// Work item w3 0155: AProjector natives and FProjectorRenderInfo (Versus RVA 0xc63c0-0xc6787).
// 0xc63c0 FProjectorRenderInfo::FProjectorRenderInfo (LTCG: this on the stack, ret 0xc)
// 0xc65b0 AProjector virtual slot 44: lazily constructed singleton (neutral name)
// 0xc6600 AProjector virtual slot 82: fills one 0x4c-byte projector slot (neutral name)
// 0xc6670 AProjector::execForceAttachProjectorOnActor
// 0xc66b0 AProjector::AttachActor (LTCG: actor in EAX, this in ESI)
// 0xc6740 AProjector::execDetachProjector
// Field names are guesses from UE2's AProjector where the offsets agree.

#include "../build.h"
#include "../../unreal_types.h"
#include "../core/memory_allocator.h"
#include "../core/name.h"
#include "../core/output_device.h"
#include "../math/core_math.h"
#include "../math/identity_matrix.h"
#include "../object/field.h"
#include "../materials/material.h"
#include "../actor/info.h"
#include "../actor/projectors.h"
#include "../object/uclass.h"
#include "../script/frame.h"

#define NULL 0

enum ENetMode { NM_Standalone = 0, NM_DedicatedServer = 1 };

class FOutputDevice;

inline UBOOL UObject::IsA(UClass *SomeBase) const
{
    for (UClass *TempClass = GetClass(); TempClass; TempClass = (UClass *)TempClass->SuperField)
        if (TempClass == SomeBase)
            return 1;
    return SomeBase == NULL;
}

// UBitmapMaterial-like class tested by the slot-82 cast; neutral name.
class UProjectedTexture : public UObject
{
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

template <class T> inline T *Cast(UObject *Src)
{
    return Src && Src->IsA(T::StaticClass()) ? (T *)Src : NULL;
}

#define P_GET_OBJECT(cls, var) cls *var = NULL; Stack.Step(Stack.Object, &var);
#define P_GET_UBOOL(var) DWORD var = 0; Stack.Step(Stack.Object, &var);
#define P_FINISH Stack.Code++;

class FProjectorRenderInfo;

class FProjectorRenderInfo
{
public:
    AProjector *Projector;   // 0x00
    INT ReferenceCount;      // 0x04
    INT Unknown08;           // 0x08
    INT Unknown0C;           // 0x0c
    DOUBLE Expires;          // 0x10
    UMaterial *Material;     // 0x18
    UMaterial *GradientTexture; // 0x1c
    BYTE FrameBufferBlendingOp; // 0x20
    BYTE MaterialBlendingOp;    // 0x21
    FMatrix Matrix;          // 0x24
    FMatrix InvMatrix;       // 0x64
    FVector BoxCenter;       // 0xa4
    FVector BoxExtent;       // 0xb0
    FPlane FrustumPlanes[6]; // 0xbc
    FMatrix WorldToTexture;  // 0x11c
    DWORD RenderFlags;       // 0x15c

    FProjectorRenderInfo(AProjector *InProjector, FLOAT InExpires);
};

inline void *operator new(unsigned int Size, const TCHAR *Tag) { return GMalloc->Malloc(Size, Tag); }
extern const TCHAR FProjectorRenderInfo_Tag[]; // L"FProjectorRenderInfo"

void appMemcpy(void *Dest, const void *Src, INT Count);

// Global at 0x10c9245c; checked before attaching (neutral name).
class FUnknownGlobal_c9245c
{
public:
    BYTE unk_0[0x28];
    struct Inner28 { BYTE unk_0[0x38]; struct Inner38 { BYTE unk_0[0x58]; INT Value; } *P; } *P28;
    BYTE unk_2c[0x54 - 0x2c];
    INT Value54;
};
extern FUnknownGlobal_c9245c *GUnknown_c9245c;

// FAKEMATCH: the original names the flags one by one; this reads their word as a whole.
FProjectorRenderInfo::FProjectorRenderInfo(AProjector *InProjector, FLOAT InExpires)
    : Projector(InProjector), ReferenceCount(0), Unknown08(0), Unknown0C(0), Expires(InExpires),
      Material(InProjector->ProjTexture),
      FrameBufferBlendingOp(InProjector->MaterialBlendingOp),
      MaterialBlendingOp(InProjector->FrameBufferBlendingOp),
      Matrix(InProjector->Matrix)
{
    InvMatrix = Matrix.Inverse();
    BoxCenter = InProjector->Box.GetCenter();
    BoxExtent = InProjector->Box.GetExtent();
    appMemcpy(FrustumPlanes, InProjector->FrustumPlanes, sizeof(FrustumPlanes));
    GradientTexture = (UMaterial *)InProjector->GradientTexture;
    WorldToTexture = InProjector->GradientMatrix;
    DWORD F = ((DWORD *)InProjector)[0x478 / 4];
    RenderFlags = ((((F >> 1 & 0x2000) | (F & 0x800)) >> 1 | (F & 0x100)) >> 1 | (F & 0x400)) >> 6
                | (InProjector->FOV != 0)
                | ((F & 0x200) && InProjector->GradientTexture ? 4 : 0);
}

// Local static of the slot-44 function.
extern UObject *GetSingleton_c65b0_Result;
extern UClass Singleton_c65b0_Class;
extern void (*GSingletonInit_cc03d4)(UObject *Obj);
UObject *StaticConstructObject(UClass *Class, UObject *InOuter, INT Name, DWORD SetFlags,
                               UObject *Template, FOutputDevice *Error, UObject *Extra1, UObject *Extra2);

template <class T> inline T *ConstructObject(UClass *Class, UObject *Outer = (UObject *)-1, INT Name = NAME_None,
                                             DWORD SetFlags = 0, UObject *Template = NULL, FOutputDevice *Error = GError,
                                             UObject *SubobjectRoot = NULL, UObject *Extra = NULL)
{
    if (Outer == (UObject *)-1)
        Outer = UObject::GetTransientPackage();
    return (T *)StaticConstructObject(Class, Outer, Name, SetFlags, Template, Error, SubobjectRoot, Extra);
}

// Near miss: same instructions as retail except register allocation of the
// zero arguments (retail keeps 0 in EAX and loads GError/Outer into ECX/EDX) and
// where `push esi` is scheduled.
UPrimitive *AProjector::GetPrimitive()
{
    if (GetSingleton_c65b0_Result)
        return (UPrimitive *)GetSingleton_c65b0_Result;
    UObject *Obj = ConstructObject<UObject>(&Singleton_c65b0_Class);
    if (Obj)
        GSingletonInit_cc03d4(Obj);
    return (UPrimitive *)(GetSingleton_c65b0_Result = Obj);
}

struct FProjectorSlot
{
    UProjectedTexture *Texture;
    FMatrix Matrix;
    UBOOL bPerspective;
    INT MaterialBlendingOp;
};

// Owner of the slot array passed to slot 82 (neutral name; layout before 0x7c unknown).
struct FProjectorSlotTable
{
    BYTE unk_0[0x7c];
    FProjectorSlot Slots[1];
};

void AProjector::ProjectOnParticles(UParticleMaterial *Out, INT Index)
{
    ((FProjectorSlotTable *)Out)->Slots[Index].Texture = Cast<UProjectedTexture>(ProjTexture);
    ((FProjectorSlotTable *)Out)->Slots[Index].Matrix = Matrix;
    ((FProjectorSlotTable *)Out)->Slots[Index].bPerspective = FOV != 0;
    ((FProjectorSlotTable *)Out)->Slots[Index].MaterialBlendingOp = FrameBufferBlendingOp;
}

void AProjector::execForceAttachProjectorOnActor(FFrame &Stack, void *const Result)
{
    P_GET_OBJECT(AActor, A);
    P_FINISH;
    AttachActor(A);
}

// Near miss (LTCG): retail passes A in EAX and copies it to a saved EDI for
// AActor::AttachProjector (this in EDI); this link passes A straight in EDI, so
// only the prologue differs (and one register in execForceAttachProjectorOnActor).
void AProjector::AttachActor(AActor *A)
{
    if (A
        && (!GUnknown_c9245c || (GUnknown_c9245c->Value54 && GUnknown_c9245c->P28->P->Value))
        && ProjTexture
        && Level->NetMode != NM_DedicatedServer) {
        CalcMatrix();
        RenderInfo = new(FProjectorRenderInfo_Tag) FProjectorRenderInfo(this, 0);
        if (RenderInfo) {
            RenderInfo->ReferenceCount++;
            A->AttachProjector(this);
        }
    }
}

void AProjector::execDetachProjector(FFrame &Stack, void *const Result)
{
    P_GET_UBOOL(Force);
    P_FINISH;
    Detach(Force);
}

// ---- Stand-ins defined so the LTCG link gives retail's register conventions. ----
FMatrix FMatrix::Inverse() const
{
    FMatrix Result;
    FLOAT Det = Determinant();
    if (Det == 0.0f)
        return GIdentityMatrix;
    FLOAT RDet = 1.0f / Det;
    for (INT i = 0; i < 4; i++)
        for (INT j = 0; j < 4; j++)
            Result.M[i][j] = RDet * M[j][i];
    return Result;
}

extern INT GAttachCount;
void AActor::AttachProjector(AProjector *Projector)
{
    if (Projector->RenderInfo && Level)
        GAttachCount++;
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_c66b0(AProjector *P, FFrame &Stack, void *R)
{
    Escape(GNatives);
    Escape(&GMalloc);
    Escape(&GUnknown_c9245c);
    Native N = (Native)&AProjector::execForceAttachProjectorOnActor;
    Escape(&N);
    (P->*N)(Stack, R);
    Native D = (Native)&AProjector::execDetachProjector;
    Escape(&D);
    (P->*D)(Stack, R);
}
#pragma inline_depth(0)
void Keep_ProjectOnParticles(AProjector *Object, UParticleMaterial *Material, INT Index)
{
    Object->AProjector::ProjectOnParticles(Material, Index);
}
#pragma inline_depth()

#pragma inline_depth(0)
void Keep_GetPrimitive(AProjector *Object)
{
    Object->AProjector::GetPrimitive();
}
#pragma inline_depth()

UObject *Driver_c65b0(AProjector *P)
{
    Escape(&GetSingleton_c65b0_Result);
    Escape(&UObject::GObjTransientPkg);
    Escape(&GError);
    Escape((void *)&Keep_GetPrimitive);
    Escape((void *)&Keep_ProjectOnParticles);
    AProjector *Q = (AProjector *)FProjectorRenderInfo_Tag;
    Escape(Q);
    return (UObject *)P->GetPrimitive();
}
// Scaffolding: the other retail caller (0x1b8241) of AttachActor, which keeps
// several values live in callee-saved registers across the call.
struct FProjectorOwner_Driver { BYTE unk_0[0x3a4]; AProjector *Projector; INT Count; AActor **Actors; };
INT Driver_1b8241(FProjectorOwner_Driver *O, INT Mode)
{
    INT Total = 0;
    for (INT i = 0; i < O->Count; i++) {
        AActor *A = O->Actors[i];
        if (Mode) {
            O->Projector->bProjectOnBackfaces = 0;
            O->Projector->AttachActor(A);
        }
        Total += O->Count + i + Mode;
    }
    return Total;
}
