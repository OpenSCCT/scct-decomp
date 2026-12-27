// projectors.h -- the actors that project a material on what they reach
// Member names, types and offsets are those of the script packages. So are the class sizes.
// No text of the game, its scripts or its editor has these names, and a unit that uses one has to
// record it as invented:
// PostEditMove, PostEditLoad, TickSpecial, ProjectOnParticles.
#ifndef VERSUS_ACTOR_PROJECTORS_H
#define VERSUS_ACTOR_PROJECTORS_H

#include "actor.h"

class UParticleMaterial;
class UShadowBitmapMaterial;
class UTexture;

// Engine.Projector, 0x47c bytes
class AProjector : public AActor {
public:
    virtual ~AProjector();
    virtual void Destroy();
    virtual void PostEditChange();
    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
        UPackageMap *Map, UActorChannel *Channel);
    virtual void PostEditMove();
    virtual void PostEditLoad();
    virtual UBOOL ShouldTrace(AActor *SourceActor, DWORD TraceFlags);
    virtual UPrimitive *GetPrimitive();
    virtual void TickSpecial(FLOAT DeltaTime);
    virtual void Attach();
    virtual void Detach(UBOOL Force);
    virtual void Abandon();
    virtual void CalcMatrix();
    virtual void ProjectOnParticles(UParticleMaterial *Material, INT Index);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    void AttachActor(AActor *Actor);

    // Functions that scripts call.
    void execAbandonProjector(FFrame &Stack, void *const Result);
    void execAttachActor(FFrame &Stack, void *const Result);
    void execAttachProjector(FFrame &Stack, void *const Result);
    void execDetachActor(FFrame &Stack, void *const Result);
    void execDetachProjector(FFrame &Stack, void *const Result);
    void execForceAttachProjectorOnActor(FFrame &Stack, void *const Result);

    FPlane FrustumPlanes[6];
    FVector FrustumVertices[8];
    FMatrix GradientMatrix;
    FMatrix Matrix;
    FVector OldLocation;
    FBox Box;
    INT FOV;
    INT MaxTraceDistance;
    FProjectorRenderInfo *RenderInfo;
    UTexture *GradientTexture;
    UMaterial *ProjTexture;
    FName ProjectTag;
    BYTE MaterialBlendingOp;
    BYTE FrameBufferBlendingOp;
    BITFIELD bProjectBSP : 1;
    BITFIELD bProjectTerrain : 1;
    BITFIELD bProjectStaticMesh : 1;
    BITFIELD bProjectParticles : 1;
    BITFIELD bProjectActor : 1;
    BITFIELD bLevelStatic : 1;
    BITFIELD bClipBSP : 1;
    BITFIELD bClipStaticMesh : 1;
    BITFIELD bProjectOnUnlit : 1;
    BITFIELD bGradient : 1;
    BITFIELD bProjectOnBackfaces : 1;
    BITFIELD bProjectOnAlpha : 1;
    BITFIELD bProjectOnParallelBSP : 1;
    BITFIELD bDynamicAttach : 1;
    BITFIELD bBorderClampMode : 1;
};

// Engine.SBulletImpact, 0x480 bytes
class ASBulletImpact : public AProjector {
public:
    virtual ~ASBulletImpact();
    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
        UPackageMap *Map, UActorChannel *Channel);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    FLOAT Lifetime;
};

// Engine.ShadowProjector, 0x498 bytes
class AShadowProjector : public AProjector {
public:
    virtual ~AShadowProjector();
    virtual void Attach();

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    AActor *ShadowActor;
    FVector LightDirection;
    FLOAT LightDistance;
    BITFIELD RootMotion : 1;
    BITFIELD bBlobShadow : 1;
    BITFIELD bShadowActive : 1;
    BITFIELD bAdaptFOV : 1;
    UShadowBitmapMaterial *ShadowTexture;
};

#endif
