// emitter_methods.cpp -- setting up and drawing an emitter actor
#include "../build.h"
#include "../object/object_unmerged.h"
#include "../math/core_math.h"
#include "../core/output_device.h"
#include "../core/containers.h"
#include "emitter.h"
#include "../object/uclass.h"

extern "C" __declspec(dllimport) int __cdecl rand(void);
inline FLOAT appFrand() { return rand() / (FLOAT)32768; }

class FOutputDevice;

inline FLOAT FRange::GetRand() const { return Max + (Min - Max) * appFrand(); }

UObject *StaticAllocateObject(UClass *Class, UObject *Outer, FName Name, DWORD Flags,
    UObject *Template, FOutputDevice *Error, UObject *Root, UObject *Unknown);       // RVA 0x1d380

// The material the particles of one emitter share.
class UParticleMaterial : public UObject {
public:
    static UClass PrivateStaticClass;

    BYTE unk_28[0x78 - 0x28];
    INT NumProjectors;
};

inline UObject *UObject::StaticConstructObject(UClass *Class, UObject *Outer, FName Name, DWORD Flags,
    UObject *Template, FOutputDevice *Error, UObject *SubobjectRoot)
{
    UObject *Object = StaticAllocateObject(Class, Outer, Name, Flags, Template, Error, 0, SubobjectRoot);
    if (Object)
        Class->ClassConstructor(Object);
    return Object;
}

class FRenderInterface {
public:
    virtual void PushState();
    virtual void PopState();
};

class UParticleEmitter : public UObject {
public:
    virtual void VirtualSlot22();
    virtual void FreeParticles();
    virtual void ResetEmitter();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void RenderParticles(struct FDynamicActor *DynamicActor, class FSceneNode *SceneNode,
        void *Projectors, FRenderInterface *RI);

    BYTE unk_28[0x1e0 - 0x28];
    DWORD unk_1e0_0 : 11;
    DWORD Disabled : 1;
    BYTE unk_1e4[0x39c - 0x1e4];
    class AEmitter *Owner;
};

// AEmitter::Initialize
void AEmitter::Initialize()
{
    if (!Initialized) {
        ParticleMaterial = (UParticleMaterial *)UObject::StaticConstructObject(
            &UParticleMaterial::PrivateStaticClass, UObject::GObjTransientPkg, NAME_None, 0, 0, GError);
        GlobalOffset = GlobalOffsetRange.GetRand();
        TimeTillReset = TimeTillResetRange.GetRand();
        Initialized = 1;
    }
    BoundingBox.Init();
}

// AEmitter::Render
void AEmitter::Render(FDynamicActor *DynamicActor, FSceneNode *SceneNode, void *Projectors,
    FRenderInterface *RI)
{
    if (!Initialized) {
        Initialize();
        return;
    }
    if (bDeleteMe)
        return;
    if (UseParticleProjectors)
        CheckForProjectors();
    INT Count = Emitters.Num();
    for (INT i = 0; i < Count; i++) {
        UParticleEmitter *Emitter = Emitters(i);
        if (Emitter) {
            Emitter->Owner = this;
            if (!Emitter->Disabled) {
                RI->PushState();
                Emitter->RenderParticles(DynamicActor, SceneNode, Projectors, RI);
                RI->PopState();
            }
        }
    }
}

// Scaffolding for the link, not part of the unit.
FVector FRangeVector::GetRand() const
{
    return FVector(X.GetRand(), Y.GetRand(), Z.GetRand());
}
void Driver_RangeVector(FRangeVector *Range, FVector *Out)
{
    Out[0] = Range[0].GetRand();
    Out[1] = Range[1].GetRand();
}
void Driver_EmitterRender(AEmitter *Emitter, void **Args, FRenderInterface *RI)
{
    Emitter->Render((FDynamicActor *)Args[0], (FSceneNode *)Args[1], Args[2], RI);
    Emitter->Render((FDynamicActor *)Args[3], (FSceneNode *)Args[1], Args[2], RI);
}
