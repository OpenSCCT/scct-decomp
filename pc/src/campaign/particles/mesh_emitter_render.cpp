// mesh_emitter_render.cpp -- drawing the particles of a mesh emitter
#include "../math/rotation_matrix_inline.h"
#include "../mesh/static_mesh.h"
#include "../render/render_interface.h"
#include "../render/scene_node.h"
#include "particle_emitter.h"

// VIEW: part of UStaticMesh, to be joined with mesh/static_mesh.h. The name is invented.
class UStaticMeshDrawing : public UStaticMesh {
public:
    // 0xc3290
    void Render(FDynamicActor *DynamicActor, FLevelSceneNode *SceneNode, void *Projectors,
                void *Lights, INT Option5, FRenderInterface *RI, INT Option7, INT Option8);
};

// UMeshEmitter::RenderParticles: draws the static mesh at each live particle and always returns 0
// (slot 32). The mesh finds the matrix of the particle in DynamicActor.
INT UMeshEmitter::RenderParticles(FDynamicActor *DynamicActor, FLevelSceneNode *SceneNode,
                                  void *Projectors, void *Lights, FRenderInterface *RI)
{
    UParticleEmitter::RenderParticles(DynamicActor, SceneNode, Projectors, Lights, RI);
    if (StaticMesh) {
        FMatrix SavedLocalToWorld = DynamicActor->LocalToWorld;
        for (INT i = 0; i < ActiveParticles; i++) {
            if (!(Particles(i).Flags & PARTICLE_Active))
                continue;
            FParticle &Particle = Particles(i);

            FVector Location = Particle.Location;
            if (CoordinateSystem == PTCS_Relative)
                Location += Owner->Location;
            FRotator Rotation(0, 0, 0);
            if (SpinParticles) {
                Rotation.Yaw =
                    (INT)(Particle.SpinsPerSecond.X * Particle.Time + Particle.StartSpin.X);
                Rotation.Pitch =
                    (INT)(Particle.SpinsPerSecond.Y * Particle.Time + Particle.StartSpin.Y);
                Rotation.Roll =
                    (INT)(Particle.SpinsPerSecond.Z * Particle.Time + Particle.StartSpin.Z);
            }

            FMatrix LocalToWorld;
            if (CoordinateSystem == PTCS_Relative) {
                if (SpinParticles)
                    LocalToWorld = FTranslationMatrix(-Owner->PrePivot) *
                                   FScaleMatrix(Particle.Size) *
                                   FRotationMatrix(Rotation) * FTranslationMatrix(Location) *
                                   FRotationMatrix(Owner->Rotation) *
                                   FTranslationMatrix(Owner->Location);
                else
                    LocalToWorld = FTranslationMatrix(-Owner->PrePivot) *
                                   FScaleMatrix(Particle.Size) *
                                   FTranslationMatrix(Location) * FRotationMatrix(Owner->Rotation) *
                                   FTranslationMatrix(Owner->Location);
            } else {
                if (SpinParticles)
                    LocalToWorld = FTranslationMatrix(-Owner->PrePivot) *
                                   FScaleMatrix(Particle.Size) *
                                   FRotationMatrix(Rotation) * FTranslationMatrix(Location);
                else
                    LocalToWorld = FTranslationMatrix(-Owner->PrePivot) *
                                   FScaleMatrix(Particle.Size) *
                                   FTranslationMatrix(Location);
            }

            CurrentParticleFade = Clamp(Particle.FadeFactor / 255.f, 0.f, 1.f);
            DynamicActor->LocalToWorld = LocalToWorld;
            ((UStaticMeshDrawing *)StaticMesh)->Render(
                DynamicActor, SceneNode, Projectors,
                !DynamicActor->Actor->IsPerPixelLightDisable() &&
                        DynamicActor->Actor->GetPerPixelLightList()
                    ? Lights
                    : 0,
                0, RI, 0, 0);
        }
        DynamicActor->LocalToWorld = SavedLocalToWorld;
    }
    return 0;
}
