// mesh_emitter_render.cpp -- UMeshEmitter::RenderParticles, a static mesh per particle
#include "sprite_emitter.h"

#pragma pack(push, 4)

// UMeshEmitter::RenderParticles
INT UMeshEmitter::RenderParticles(FDynamicActor *DynamicActor, FSceneNode *SceneNode,
                                  TList<FDynamicLight *> *Lights, FRenderInterface *RI)
{
    AllParticlesDead = 0;
    if (!StaticMesh)
        return 0;
    if (!BoundingBox.IsValid())
        return 0;

    UBOOL Lit = UseMeshBlendMode && SceneNode->Viewport->IsLit();
    RI->EnableLighting(Lit, 0, 0, 0, FSphere(&BoundingBox.Min, 2));
    INT LightIndex = 0;
    if (Lit) {
        Owner->bUnlit = 0;
        RI->SetAmbientLight(DynamicActor->AmbientColor);
        for (TList<FDynamicLight *> *Light = Lights; Light; Light = Light->Next)
            RI->SetLight(LightIndex++, Light->Element);
    }

    FVertexStream *Streams[9] = { &StaticMesh->VertexStream };
    INT NumStreams = 1;
    for (INT i = 0; i < StaticMesh->UVStreams.Num(); i++)
        Streams[NumStreams++] = &StaticMesh->UVStreams(i);
    RI->SetVertexStreams(0, Streams, NumStreams);
    RI->SetIndexBuffer(&StaticMesh->IndexBuffer, 0);

    if (RI->CurrentPass == 1) {
        RI->VirtualSlot14(0, Owner->bSideFadeEffect, Owner->HeatIntensity);
    } else if (RI->CurrentPass == 13) {
        RI->VirtualSlot18(Owner->bEMFIsOn, Owner->EMFIntensity, 0);
    } else if (RI->CurrentPass == 14) {
        RI->VirtualSlot19(Owner->bEMFIsOn, Owner->EMFOpacity, 0);
    }

    INT NumRendered = 0;
    for (INT SectionIndex = 0; SectionIndex < StaticMesh->Sections.Num(); SectionIndex++) {
        FStaticMeshSection &Section = StaticMesh->Sections(SectionIndex);
        UMaterial *Material = StaticMesh->GetSkin(Owner, SectionIndex);
        FParticle *Particle = Particles;
        if (!Section.NumPrimitives)
            continue;

        if (!UseMeshBlendMode) {
            Owner->ParticleMaterial->ParticleBlending = DrawStyle;
            Owner->ParticleMaterial->BitmapMaterial = Cast<UBitmapMaterial>(Material);
            Owner->ParticleMaterial->BlendBetweenSubdivisions = 0;
            Owner->ParticleMaterial->RenderTwoSided = RenderTwoSided;
            Owner->ParticleMaterial->UseTFactor = 1;
            Owner->ParticleMaterial->AlphaTest = AlphaTest;
            Owner->ParticleMaterial->AlphaRef = AlphaRef;
            Owner->ParticleMaterial->AcceptsProjectors = AcceptsProjectors;
            Owner->ParticleMaterial->ZTest = ZTest;
            Owner->ParticleMaterial->ZWrite = ZWrite;
            Owner->ParticleMaterial->Wireframe = 0;
            RI->SetMaterial(Owner->ParticleMaterial, 0);
        } else {
            static UColorModifier *ColorModifier;
            if (!ColorModifier) {
                ColorModifier = ConstructObject<UColorModifier>(UColorModifier::StaticClass(),
                                                                UObject::GObjTransientPkg);
                GGlobalTempObjects->GlobalObjectPtrs.AddItem((UObject **)&ColorModifier);
            }
            if (UseParticleColor) {
                ColorModifier->Material = Material;
                RI->SetMaterial(ColorModifier, 0);
            } else {
                RI->SetMaterial(Material, 0);
            }
        }

        for (INT i = 0; i < ActiveParticles; i++) {
            if (!(Particle->Flags & 1)) {
                Particle++;
                continue;
            }
            NumRendered++;

            FVector Location = Particle->Location;
            FRotator Rotation;
            if (SpinParticles) {
                Rotation.Yaw = (INT)(Particle->SpinsPerSecond.X * Particle->Time
                                     + Particle->StartSpin.X);
                Rotation.Pitch = (INT)(Particle->SpinsPerSecond.Y * Particle->Time
                                       + Particle->StartSpin.Y);
                Rotation.Roll = (INT)(Particle->SpinsPerSecond.Z * Particle->Time
                                      + Particle->StartSpin.Z);
            }

            FMatrix LocalToWorld;
            if (CoordinateSystem == PTCS_Relative) {
                AEmitter *Emitter = Owner;
                if (SpinParticles)
                    LocalToWorld = FTranslationMatrix(-Emitter->PrePivot)
                        * FScaleMatrix(Particle->Size) * FRotationMatrix(Rotation)
                        * FTranslationMatrix(Location) * FRotationMatrix(Emitter->Rotation)
                        * FTranslationMatrix(Emitter->Location);
                else
                    LocalToWorld = FTranslationMatrix(-Emitter->PrePivot)
                        * FScaleMatrix(Particle->Size) * FTranslationMatrix(Location)
                        * FRotationMatrix(Emitter->Rotation)
                        * FTranslationMatrix(Emitter->Location);
            } else {
                if (SpinParticles)
                    LocalToWorld = FTranslationMatrix(-Owner->PrePivot)
                        * FScaleMatrix(Particle->Size) * FRotationMatrix(Rotation)
                        * FTranslationMatrix(Location);
                else
                    LocalToWorld = FTranslationMatrix(-Owner->PrePivot)
                        * FScaleMatrix(Particle->Size) * FTranslationMatrix(Location);
            }

            RI->VirtualSlot12(Particle->Color);
            RI->SetTransform(0, LocalToWorld);
            RI->DrawPrimitive(Section.IsStrip != 0, Section.FirstIndex, Section.NumPrimitives,
                              Section.MinVertexIndex, Section.MaxVertexIndex);
            Particle++;
        }
    }
    return NumRendered;
}

#pragma pack(pop)

// Scaffolding for the link, not part of the unit.
INT (UMeshEmitter::*GDriverRender)(FDynamicActor *, FSceneNode *, TList<FDynamicLight *> *,
                                   FRenderInterface *) = &UMeshEmitter::RenderParticles;
