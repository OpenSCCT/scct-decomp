// versus_mesh_emitter.cpp -- particle emitters that draw a static mesh per particle
//
// UMeshEmitter and the two overridden names come from the class registration and from the parent
// class' recorded methods. Members without evidence are named by offset.
#include "versus_build.h"
#include "unreal_types.h"
#include "versus_core_math.h"


extern "C" double __cdecl sqrt(double);
#pragma intrinsic(sqrt)

template <class T> inline T Max(const T A, const T B) { return (A >= B) ? A : B; }
template <class T> inline T Max3(const T A, const T B, const T C) { return Max(Max(A, B), C); }

inline FLOAT FVector::GetMax() const { return Max3(X, Y, Z); }

inline FLOAT FRange::GetMax() const { return ::Max(Min, Max); }

__forceinline FLOAT FRangeVector::GetMax() const { return Max3(X.GetMax(), Y.GetMax(), Z.GetMax()); }

class UStaticMesh {
public:
    BYTE unk_0[0x28];
    FBox BoundingBox;
};

class AActor {
public:
    BYTE unk_0[0xbc];
    FVector Velocity;
};

class UParticleEmitter {
public:
    virtual void Initialize(INT InMaxParticles);
    virtual INT UpdateParticles(FLOAT DeltaTime);

    BYTE unk_4[0x34 - 0x4];
    FVector ExtentMultiplier;
    BYTE unk_40[0x90 - 0x40];
    FVector RealExtentMultiplier;
    BYTE unk_9c[0xc0 - 0x9c];
    FBox BoundingBox;
    BYTE unk_d8[0x1e0 - 0xd8];
    DWORD unk_1e0_0 : 27;
    DWORD UniformSize : 1;
    BYTE unk_1e4[0x294 - 0x1e4];
    FRangeVector StartSizeRange;
    BYTE unk_2ac[0x39c - 0x2ac];
    AActor *Owner;
    BYTE unk_3a0[0x3d8 - 0x3a0];
    FLOAT MaxSizeScale;
    BYTE unk_3dc[0x3e8 - 0x3dc];
};

class UMeshEmitter : public UParticleEmitter {
public:
    virtual void Initialize(INT InMaxParticles);
    virtual INT UpdateParticles(FLOAT DeltaTime);

    FVector MeshExtent;
    UStaticMesh *StaticMesh;
};

// UMeshEmitter::Initialize
void UMeshEmitter::Initialize(INT InMaxParticles)
{
    UParticleEmitter::Initialize(InMaxParticles);
    if (StaticMesh) {
        MeshExtent.X = Max(StaticMesh->BoundingBox.Min.X, StaticMesh->BoundingBox.Max.X);
        MeshExtent.Y = Max(StaticMesh->BoundingBox.Min.Y, StaticMesh->BoundingBox.Max.Y);
        MeshExtent.Z = Max(StaticMesh->BoundingBox.Min.Z, StaticMesh->BoundingBox.Max.Z);
        MeshExtent -= StaticMesh->BoundingBox.GetCenter();
    }
    RealExtentMultiplier = ExtentMultiplier * MeshExtent;
}

// UMeshEmitter::UpdateParticles
INT UMeshEmitter::UpdateParticles(FLOAT DeltaTime)
{
    INT ActiveCount = UParticleEmitter::UpdateParticles(DeltaTime);
    if (BoundingBox.Min.X - BoundingBox.Max.X != 1.f) {
        FLOAT Size = MaxSizeScale;
        if (UniformSize)
            Size *= StartSizeRange.X.GetMax();
        else
            Size *= StartSizeRange.GetMax();
        BoundingBox = BoundingBox.ExpandBy(MeshExtent.GetMax() * Size * 2.f);
        if (Owner)
            BoundingBox = BoundingBox.ExpandBy(Owner->Velocity.Size() * Size);
    }
    return ActiveCount;
}

// Scaffolding for the link, not part of the unit.
void Driver_Emitter(UMeshEmitter *Emitter, INT Count, FLOAT DeltaTime, FBox &Box)
{
    Emitter->UMeshEmitter::Initialize(Count);
    Emitter->UMeshEmitter::UpdateParticles(DeltaTime);
    Box = Box.ExpandBy(DeltaTime);
    Box = Box.ExpandBy(DeltaTime * 2.0f);
}
