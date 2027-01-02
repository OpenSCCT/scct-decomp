// mesh_emitter_life.cpp -- an emitter whose particles are static meshes: setting up, moving and fading
#include "../math/app_math.h"
#include "../mesh/static_mesh.h"
#include "../render/render_interface.h"
#include "particle_emitter.h"
#include "range_limits.h"

// UMeshEmitter::PostEditChange: a property was changed in the editor.
void UMeshEmitter::PostEditChange()
{
    UParticleEmitter::PostEditChange();
    CleanUp();
    Initialize(MaxParticles);
}

// UMeshEmitter::Initialize: takes the size of the mesh for the collision of a particle.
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
    if (DampingFactorRange.X.Max != DampingFactorRange.Z.Max)
        DampingFactorRange.X.Max = DampingFactorRange.Z.Max;
    if (DampingFactorRange.Y.Max != DampingFactorRange.Z.Max)
        DampingFactorRange.Y.Max = DampingFactorRange.Z.Max;
}

// UMeshEmitter::VirtualSlot36: lets the device fade the mesh by the time of the particle.
void UMeshEmitter::VirtualSlot36(FRenderInterface *RI)
{
    UBOOL bBlend = RI && (FadeIn || FadeOut) && UseFade;
    if (bBlend)
        RI->PushBlend(0, 1, CurrentParticleFade, 0.f, 0.f);
}

// UMeshEmitter::UpdateParticles: moves the particles and grows the box around them by the largest mesh.
INT UMeshEmitter::UpdateParticles(FLOAT DeltaTime)
{
    INT ActiveCount = UParticleEmitter::UpdateParticles(DeltaTime);
    FLOAT Size = MaxSizeScale;
    if (UniformSize)
        Size *= StartSizeRange.X.GetMax();
    else
        Size *= StartSizeRange.GetMax();
    BoundingBox = BoundingBox.ExpandBy(Size * MeshExtent.GetMax() * 2.f);
    if (Owner)
        BoundingBox = BoundingBox.ExpandBy(Owner->PrePivot.Size() * Size);
    return ActiveCount;
}
