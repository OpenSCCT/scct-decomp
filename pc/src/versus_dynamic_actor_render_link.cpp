// versus_dynamic_actor_render_link.cpp -- link context for versus_dynamic_actor_render.cpp: copies of
// recorded bodies under the class names of versus_dynamic_actor_render_types.h. Link-time code
// generation takes each callee's register convention from them. Nothing here is counted.
#include "versus_dynamic_actor_render_types.h"

// 0x117c60 and 0xc2120
template <class T> __declspec(noinline) T *Cast(UObject *Src)
{
    if (Src == 0)
        return 0;
    for (UClass *Class = Src->Class; Class != 0; Class = Class->SuperField)
        if (Class == &T::PrivateStaticClass)
            return (T *)Src;
    return 0;
}

template USkeletalMesh *Cast<USkeletalMesh>(UObject *Src);
template AEmitter *Cast<AEmitter>(UObject *Src);

// 0x90de0
class FMalloc {
public:
    virtual void *Malloc(DWORD Count, const TCHAR *Tag);
};
extern FMalloc *GMalloc;
extern const TCHAR NewTag[];

inline void *operator new(unsigned int Size, const TCHAR *Tag) { return GMalloc->Malloc(Size, Tag); }

template <class T> __declspec(noinline) INT RemoveItem(TArray<T> &Array, const T &Item)
{
    INT OriginalNum = Array.Num();
    for (INT Index = 0; Index < Array.Num(); Index++)
        if (Array(Index) == Item)
            Array.Remove(Index--);
    return OriginalNum - Array.Num();
}

struct FLeafRef {
    unsigned short Index;
    unsigned short unk_2;
};

class UModel {
public:
    BYTE unk_00[0xbc];
    FLeafRef *Leaves;
};

class ULevel {
public:
    BYTE unk_00[0x13c];
    UModel *Model;                                      // 0x13c
    BYTE unk_140[0x4a8c - 0x140];
    TArray<AActor *> *LeafActors;                       // 0x4a8c
};

__declspec(noinline) void AActor::Invalidate()
{
    RenderRevision++;
    if (unk_250) {
        for (INT i = 0; i < RenderLeaves.Num(); i++)
            RemoveItem(XLevel->LeafActors[XLevel->Model->Leaves[RenderLeaves(i)].Index],
                       (AActor *const &)this);
    }
}

// 0x90c90
__declspec(noinline) FDynamicActor *AActor::GetDynamicActor()
{
    if (!DynamicActor)
        DynamicActor = new (NewTag) FDynamicActor(this);
    if (DynamicActor->Revision != RenderRevision)
        UpdateRenderLeaves();
    return DynamicActor;
}

extern const FVector &GMath_UnitX;
extern const FVector &GMath_Zero;

// 0x114ad0
__declspec(noinline) FDynamicActor::FDynamicActor(AActor *InActor)
{
    Actor = InActor;
    Revision = -1;
    *(INT *)(unk_8 + 4) = 0;
    BoundingBox.Min = GMath_UnitX;
    BoundingBox.Max = GMath_Zero;
    unk_c0 = 0;
    unk_c4 = 0;
    unk_cc.Min = GMath_UnitX;
    unk_cc.Max = GMath_Zero;
    Lights = 0;
    unk_ec = 0;
    SectionLights = 0;
    Projectors = 0;
}

// 0x4f800
__declspec(noinline) UBOOL FBox::CheckValid() const { return Min.X - Max.X != 1.f; }

void Escape(void *);

class UParticleEmitter : public UObject {
public:
    virtual void unk_v58();
    virtual void unk_v5c();
    virtual void unk_v60();
    virtual void unk_v64();
    virtual void unk_v68();
    virtual void unk_v6c();
    virtual void unk_v70();
    virtual void unk_v74();
    virtual void RenderParticles(FDynamicActor *DynamicActor, FSceneNode *SceneNode,
                                 void *Projectors, FRenderInterface *RI);
    BYTE unk_28[0x1e0 - 0x28];
    BITFIELD unk_1e0_b0 : 11;                           // 0x1e0
    BITFIELD Disabled : 1;
    BYTE unk_1e4[0x39c - 0x1e4];
    AEmitter *Owner;                                    // 0x39c
};

class FEmitterFields {
public:
    virtual void unk_v0();
    virtual void unk_v4();
    virtual void unk_v8();
    virtual void unk_vc();
    virtual void unk_v10();
    virtual void unk_v14();
    virtual void unk_v18();
    virtual void unk_v1c();
    virtual void unk_v20();
    virtual void unk_v24();
    virtual void unk_v28();
    virtual void unk_v2c();
    virtual void unk_v30();
    virtual void unk_v34();
    virtual void unk_v38();
    virtual void unk_v3c();
    virtual void unk_v40();
    virtual void unk_v44();
    virtual void unk_v48();
    virtual void unk_v4c();
    virtual void unk_v50();
    virtual void unk_v54();
    virtual void unk_v58();
    virtual void unk_v5c();
    virtual void unk_v60();
    virtual void unk_v64();
    virtual void unk_v68();
    virtual void unk_v6c();
    virtual void unk_v70();
    virtual void unk_v74();
    virtual void unk_v78();
    virtual void unk_v7c();
    virtual void unk_v80();
    virtual void unk_v84();
    virtual void unk_v88();
    virtual void unk_v8c();
    virtual void unk_v90();
    virtual void unk_v94();
    virtual void unk_v98();
    virtual void unk_v9c();
    virtual void unk_va0();
    virtual void unk_va4();
    virtual void unk_va8();
    virtual void unk_vac();
    virtual void unk_vb0();
    virtual void unk_vb4();
    virtual void unk_vb8();
    virtual void unk_vbc();
    virtual void unk_vc0();
    virtual void unk_vc4();
    virtual void unk_vc8();
    virtual void unk_vcc();
    virtual void unk_vd0();
    virtual void unk_vd4();
    virtual void unk_vd8();
    virtual void unk_vdc();
    virtual void unk_ve0();
    virtual void unk_ve4();
    virtual void unk_ve8();
    virtual void unk_vec();
    virtual void unk_vf0();
    virtual void unk_vf4();
    virtual void unk_vf8();
    virtual void unk_vfc();
    virtual void unk_v100();
    virtual void unk_v104();
    virtual void unk_v108();
    virtual void unk_v10c();
    virtual void unk_v110();
    virtual void unk_v114();
    virtual void unk_v118();
    virtual void unk_v11c();
    virtual void unk_v120();
    virtual void unk_v124();
    virtual void unk_v128();
    virtual void unk_v12c();
    virtual void unk_v130();
    virtual void unk_v134();
    virtual void Initialize();                          // slot 78
    virtual INT UpdateProjectors();                     // slot 79
    BYTE unk_04[0x2f8 - 4];
    TArray<UParticleEmitter *> Emitters;                // 0x2f8
    BYTE unk_304[0x328 - 0x304];
    INT Initialized;                                    // 0x328
    BYTE unk_32c[0x360 - 0x32c];
    BITFIELD unk_360_b0 : 1;                            // 0x360
    BITFIELD UseParticleProjectors : 1;
};


// 0xaef70
__declspec(noinline) void AEmitter::Render(FDynamicActor *DynamicActor, FSceneNode *SceneNode,
                                           void *Projectors, FRenderInterface *RI)
{
    FEmitterFields *Fields = (FEmitterFields *)this;
    if (!Fields->Initialized) {
        Fields->Initialize();
        return;
    }
    if (bDeleteMe)
        return;
    if (Fields->UseParticleProjectors)
        Fields->UpdateProjectors();
    INT Count = Fields->Emitters.Num();
    for (INT i = 0; i < Count; i++) {
        UParticleEmitter *Emitter = Fields->Emitters(i);
        if (Emitter) {
            Emitter->Owner = this;
            if (!Emitter->Disabled) {
                RI->unk_v00();
                Emitter->RenderParticles(DynamicActor, SceneNode, Projectors, RI);
                RI->unk_v04();
            }
        }
    }
}
