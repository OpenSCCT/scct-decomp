// versus_emitter_methods.cpp -- setting up and drawing an emitter actor
#include "versus_build.h"
#include "unreal_object.h"
#include "unreal_math.h"

extern "C" __declspec(dllimport) int __cdecl rand(void);
inline FLOAT appFrand() { return rand() / (FLOAT)32768; }

class FOutputDevice;
extern FOutputDevice *GError;
extern UObject *GObjTransientPkg;
extern const FVector &GMath_UnitX;
extern const FVector &GMath_Zero;

template<class T> class TArray {
public:
    T *Data;
    INT ArrayNum;
    INT ArrayMax;

    INT Num() const { return ArrayNum; }
    T &operator()(INT Index) { return Data[Index]; }
};

struct FBox {
    FVector Min;
    FVector Max;

    void Set(const FVector &InMin, const FVector &InMax)
    {
        Min = InMin;
        Max = InMax;
    }
};

// A random range. This build stores the upper bound first.
struct FRange {
    FLOAT Max;
    FLOAT Min;

    FLOAT GetRand() const { return Min + (Max - Min) * appFrand(); }
};

struct FRangeVector {
    FRange X;
    FRange Y;
    FRange Z;

    FVector GetRand() const;
};

class UClass : public UObject {
public:
    BYTE unk_28[0x104 - 0x28];
    void (*ClassConstructor)(void *);
};

UObject *StaticAllocateObject(UClass *Class, UObject *Outer, FName Name, DWORD Flags,
    UObject *Template, FOutputDevice *Error, UObject *Root, UObject *Unknown);       // RVA 0x1d380

// The material the particles of one emitter share.
class UParticleMaterial : public UObject {
public:
    static UClass PrivateStaticClass;

    BYTE unk_28[0x78 - 0x28];
    INT NumProjectors;
};

inline UObject *StaticConstructObject(UClass *Class, UObject *Outer, FName Name, DWORD Flags,
    UObject *Template, FOutputDevice *Error)
{
    UObject *Object = StaticAllocateObject(Class, Outer, Name, Flags, Template, Error, 0, 0);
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
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void RenderParticles(class FDynamicActor *DynamicActor, class FSceneNode *SceneNode,
        void *Projectors, FRenderInterface *RI);

    BYTE unk_28[0x1e0 - 0x28];
    DWORD unk_1e0_0 : 11;
    DWORD Disabled : 1;
    BYTE unk_1e4[0x39c - 0x1e4];
    class AEmitter *Owner;
};

class AEmitter : public UObject {
public:
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();
    virtual void VirtualSlot62();
    virtual void VirtualSlot63();
    virtual void VirtualSlot64();
    virtual void VirtualSlot65();
    virtual void VirtualSlot66();
    virtual void VirtualSlot67();
    virtual void VirtualSlot68();
    virtual void VirtualSlot69();
    virtual void VirtualSlot70();
    virtual void VirtualSlot71();
    virtual void VirtualSlot72();
    virtual void VirtualSlot73();
    virtual void VirtualSlot74();
    virtual void VirtualSlot75();
    virtual void VirtualSlot76();
    virtual void VirtualSlot77();
    virtual void Initialize();                              // slot 78
    virtual INT UpdateProjectors();                   // slot 79
    void Render(FDynamicActor *DynamicActor, FSceneNode *SceneNode, void *Projectors,
        FRenderInterface *RI);

    BYTE unk_28[0x2e8 - 0x28];
    DWORD unk_2e8_0 : 15;
    DWORD bDeleteMe : 1;
    BYTE unk_2ec[0x2f8 - 0x2ec];
    TArray<UParticleEmitter *> Emitters;
    DWORD AutoDestroy : 1;
    DWORD AutoReset : 1;
    FRangeVector GlobalOffsetRange;
    FRange TimeTillResetRange;
    INT Initialized;
    FBox BoundingBox;
    FVector GlobalOffset;
    FLOAT EmitterRadius;
    FLOAT EmitterHeight;
    FLOAT TimeTillReset;
    UParticleMaterial *ParticleMaterial;
    DWORD ActorForcesEnabled : 1;
    DWORD UseParticleProjectors : 1;
};

// AEmitter::Initialize
void AEmitter::Initialize()
{
    if (!Initialized) {
        ParticleMaterial = (UParticleMaterial *)StaticConstructObject(
            &UParticleMaterial::PrivateStaticClass, GObjTransientPkg, NAME_None, 0, 0, GError);
        GlobalOffset = GlobalOffsetRange.GetRand();
        TimeTillReset = TimeTillResetRange.GetRand();
        Initialized = 1;
    }
    BoundingBox.Set(GMath_UnitX, GMath_Zero);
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
        UpdateProjectors();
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
