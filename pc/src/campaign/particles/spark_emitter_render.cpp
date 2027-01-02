// spark_emitter_render.cpp -- drawing the sparks of an emitter
#include "../core/compiled_out_check.h"
#include "particle_pass.h"

// Draws lines (table 0x110d341c). The name is invented.
struct FSparkPass : public FMaterialPass {
    INT FirstVertex;                        // 0x1c
    INT NumLines;                           // 0x20

    FSparkPass(const void *InConstants, INT InFirstVertex, INT InNumLines);
    virtual void Draw(FRenderInterface *RI)                                         // 0x124000
    {
        RI->DrawPrimitive(4, FirstVertex, NumLines);
    }
};

// FSparkPass::FSparkPass: a pass that draws InNumLines lines.
FSparkPass::FSparkPass(const void *InConstants, INT InFirstVertex, INT InNumLines)
    : FMaterialPass(8, InConstants, true, false), FirstVertex(InFirstVertex), NumLines(InNumLines)
{
}

// Made when sparks are first seen in thermal vision. The name is invented.
extern USCX_thermalvision_material *GSparkThermalMaterial;      // 0x111f9ef0

// USparkEmitter::RenderParticles: draws the live sparks as lines and returns how many there
// are (slot 32).
INT USparkEmitter::RenderParticles(FDynamicActor *DynamicActor, FLevelSceneNode *SceneNode,
                                   void *Projectors, void *Lights, FRenderInterface *RI)
{
    UParticleEmitter::RenderParticles(DynamicActor, SceneNode, Projectors, Lights, RI);
    if (!Material)
        return 0;

    INT NumVisible = 0;
    if (ActiveParticles > 0) {
        for (INT i = 0; i < ActiveParticles; i++) {
            if (Particles(i).Flags & PARTICLE_Active)
                NumVisible++;
        }
        if (!NumVisible)
            return 0;

        check(Owner);
        FSparkVertexStream Stream(this, NumVisible);
        FMatrix LocalToWorld;
        if (CoordinateSystem == PTCS_Relative)
            LocalToWorld = FRotationMatrix(Owner->Rotation) * FTranslationMatrix(Owner->Location);
        else
            LocalToWorld = FMatrix::Identity;
        RI->SetTransform(0, LocalToWorld, 1.f, 1.f);
        INT FirstVertex = RI->SetDynamicStream(&Stream, 0, false);

        AActor *Actor = DynamicActor->Actor;
        FParticleConstants Constants;
        if (!DynamicActor->Actor->IsPerPixelLightDisable() &&
            DynamicActor->Actor->GetPerPixelLightList() && Lights)
            Constants.SetLights(Lights, RI, &LocalToWorld);
        Constants.unk_34 = HasSpecular(Actor, RI);
        Constants.HasEnvironment = HasEnvironment(Actor, RI, SceneNode);

        AZoneInfo *Zone = GetZoneActor(SceneNode->Level, Actor->Region.ZoneNumber);
        if (Zone && Zone->NoLightEnvBrightness / 255.f < 1.f) {
            FLOAT Active = Zone->DynamicLightCount > 0
                               ? (FLOAT)Zone->ActiveLightCount / Zone->DynamicLightCount
                               : 1.f;
            Constants.EnvironmentFade = 1.f - Active;
            Constants.EnvironmentKeep = Zone->NoLightEnvBrightness / 255.f;
        }

        FSparkPass Pass(&Constants, FirstVertex, NumVisible * PrimitivesPerParticle);
        Pass.unk_10 = 0;
        switch (SceneNode->Viewport->Actor->RendMap) {
        case REN_ThermalVision: {
            if (!GSparkThermalMaterial) {
                GSparkThermalMaterial = ConstructObject<USCX_thermalvision_material>(
                    USCX_thermalvision_material::StaticClass());
                GGlobalTempObjects->GlobalObjectPtrs.AddItem((UObject **)&GSparkThermalMaterial);
            }
            FLOAT Heat = Zone && Zone->bAmbientHeat ? Zone->AmbientHeatLevel : 0.f;
            if (Actor->bSideFadeEffect)
                GSparkThermalMaterial->SetSideFadeIntensity(Heat + Actor->HeatIntensity);
            else
                GSparkThermalMaterial->SetSideFadeIntensity(-Actor->HeatIntensity - Heat);
            GSparkThermalMaterial->bUseTexAlpha = Material->GetBlendingMode() == 1;
            GSparkThermalMaterial->SetThermalRange(
                SceneNode->Viewport->Actor->XLevel->GetLevelInfo()->fThermalFar,
                SceneNode->Viewport->Actor->XLevel->GetLevelInfo()->fThermalNear);
            if (RI->PassKind == 5) {
                GSparkThermalMaterial->SetThermalOpacity(Actor->HeatOpacity);
                GSparkThermalMaterial->bZWrite = 0;
            } else {
                GSparkThermalMaterial->bZWrite = 1;
            }
            GSparkThermalMaterial->BaseMaterial = Material;
            if (Material)
                GSparkThermalMaterial->HeatMaterial =
                    Material->HeatMaterial ? Material->HeatMaterial : Material->GetBaseMaterial();
            else
                GSparkThermalMaterial->HeatMaterial = 0;
            if (IsDrawnInPass(GSparkThermalMaterial, RI))
                GSparkThermalMaterial->SetupPass(RI, &Pass);
            break;
        }
        case REN_StateVision:
            RI->VirtualSlot53((INT)&Pass);
            break;
        case REN_NoParticles:
            break;
        default:
            if (Material && Material->IsShaderMaterial()) {
                if (IsDrawnInPass(Material, RI))
                    Material->SetupPass(RI, &Pass);
            } else {
                RI->VirtualSlot50((INT)&Pass, 0);
            }
            break;
        }
    }
    return NumVisible;
}
