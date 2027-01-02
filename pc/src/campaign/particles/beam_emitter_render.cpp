// beam_emitter_render.cpp -- drawing the beams of an emitter
#include "../core/compiled_out_check.h"
#include "particle_pass.h"

// The part of the buffers that one pass draws. The name is invented.
struct FBeamSection {
    _WORD FirstIndex;
    _WORD MaxIndex;
    _WORD NumTriangles;
};

// Draws one sheet of every beam (table 0x110d3254). The name is invented.
struct FBeamPass : public FMaterialPass {
    const FBeamSection *Section;            // 0x1c

    FBeamPass(const void *InConstants, const FBeamSection *InSection);
    virtual void Draw(FRenderInterface *RI)                                         // 0x11f940
    {
        RI->DrawIndexedPrimitive(0, Section->FirstIndex, Section->NumTriangles, 0,
                                 Section->MaxIndex);
    }
};

// FBeamPass::FBeamPass: a pass that draws InSection.
FBeamPass::FBeamPass(const void *InConstants, const FBeamSection *InSection)
    : FMaterialPass(8, InConstants, true, false), Section(InSection)
{
}

// VIEW: FBeamVertexStream, to be joined with particles/particle_buffers.h: only the order of the
// constructor differs
class FBeamPointStream : public FParticleVertexStream {
public:
    UBeamEmitter    *Emitter;               // 0x20
    FLevelSceneNode *SceneNode;             // 0x24
    INT NumParticles;                       // 0x28

    FBeamPointStream(UBeamEmitter *InEmitter, INT InNumParticles, FLevelSceneNode *InSceneNode);
    virtual INT  GetSize();                                                         // 0x122060
    virtual void GetStreamData(void *Dest, INT First, INT Count);                   // 0x122080
};

// VIEW: FBeamIndexBuffer, to be joined with particles/particle_buffers.h: only the order of the
// constructor differs
class FBeamSheetIndexBuffer : public FIndexBuffer {
public:
    UBeamEmitter *Emitter;                  // 0x14
    INT NumParticles;                       // 0x18

    FBeamSheetIndexBuffer(UBeamEmitter *InEmitter, INT InNumParticles);
    virtual INT  GetRevision() { return 1; }                                        // 0x11fc40
    virtual INT  GetSize();                                                         // 0x11fc50
    virtual void GetContents(void *Dest);                                           // 0x11fc60
};

// FBeamVertexStream::FBeamVertexStream: the corners of InNumParticles beams in a view.
FBeamPointStream::FBeamPointStream(UBeamEmitter *InEmitter, INT InNumParticles,
                                   FLevelSceneNode *InSceneNode)
    : Emitter(InEmitter), NumParticles(InNumParticles)
{
    SceneNode = InSceneNode;
}

// FBeamIndexBuffer::FBeamIndexBuffer: the triangles of InNumParticles beams.
FBeamSheetIndexBuffer::FBeamSheetIndexBuffer(UBeamEmitter *InEmitter, INT InNumParticles)
    : NumParticles(InNumParticles)
{
    CacheId = MakeCacheID(GNextCacheId, CID_ParticleIndexBuffer);
    Emitter = InEmitter;
}

// Made when beams are first seen in thermal vision. The name is invented.
extern USCX_thermalvision_material *GBeamThermalMaterial;       // 0x111f9ee4

// UBeamEmitter::RenderParticles: draws the live beams, sheet by sheet, and returns how many there
// are (slot 32).
INT UBeamEmitter::RenderParticles(FDynamicActor *DynamicActor, FLevelSceneNode *SceneNode,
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
    }
    if (!NumVisible)
        return 0;

    check(Owner);
    FBeamPointStream Stream(this, NumVisible, SceneNode);
    FBeamSheetIndexBuffer Indices(this, NumVisible);
    FMatrix LocalToWorld;
    if (CoordinateSystem == PTCS_Relative)
        LocalToWorld = FRotationMatrix(Owner->Rotation) * FTranslationMatrix(Owner->Location);
    else
        LocalToWorld = FMatrix::Identity;
    RI->SetTransform(0, LocalToWorld, 1.f, 1.f);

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

    FBeamSection Section;
    Section.FirstIndex = RI->SetDynamicStream(&Stream, &Indices, true);
    Section.MaxIndex = NumVisible * VerticesPerParticle - 1;
    Section.NumTriangles = NumVisible * PrimitivesPerParticle / SheetsUsed;
    INT IndicesPerSheet = NumVisible * IndicesPerParticle / SheetsUsed;

    switch (SceneNode->Viewport->Actor->RendMap) {
    case REN_ThermalVision: {
        if (!GBeamThermalMaterial) {
            GBeamThermalMaterial = ConstructObject<USCX_thermalvision_material>(
                USCX_thermalvision_material::StaticClass());
            GGlobalTempObjects->GlobalObjectPtrs.AddItem((UObject **)&GBeamThermalMaterial);
        }
        FLOAT Heat = Zone && Zone->bAmbientHeat ? Zone->AmbientHeatLevel : 0.f;
        if (Actor->bSideFadeEffect)
            GBeamThermalMaterial->SetSideFadeIntensity(Heat + Actor->HeatIntensity);
        else
            GBeamThermalMaterial->SetSideFadeIntensity(-Actor->HeatIntensity - Heat);
        GBeamThermalMaterial->bUseTexAlpha = Material->GetBlendingMode() == 1;
        GBeamThermalMaterial->SetThermalRange(
            SceneNode->Viewport->Actor->XLevel->GetLevelInfo()->fThermalFar,
            SceneNode->Viewport->Actor->XLevel->GetLevelInfo()->fThermalNear);
        if (RI->PassKind == 5) {
            GBeamThermalMaterial->SetThermalOpacity(Actor->HeatOpacity);
            GBeamThermalMaterial->bZWrite = 0;
        } else {
            GBeamThermalMaterial->bZWrite = 1;
        }
        GBeamThermalMaterial->BaseMaterial = Material;
        if (Material)
            GBeamThermalMaterial->HeatMaterial =
                Material->HeatMaterial ? Material->HeatMaterial : Material->GetBaseMaterial();
        else
            GBeamThermalMaterial->HeatMaterial = 0;
        if (IsDrawnInPass(GBeamThermalMaterial, RI)) {
            for (INT i = 0; i < SheetsUsed; i++) {
                FBeamPass Pass(&Constants, &Section);
                Pass.unk_10 = 0;
                GBeamThermalMaterial->SetupPass(RI, &Pass);
                Section.FirstIndex += IndicesPerSheet;
            }
        }
        break;
    }
    case REN_StateVision:
        for (INT i = 0; i < SheetsUsed; i++) {
            FBeamPass Pass(&Constants, &Section);
            Pass.unk_10 = 0;
            RI->VirtualSlot53((INT)&Pass);
            Section.FirstIndex += IndicesPerSheet;
        }
        break;
    case REN_NoParticles:
        break;
    default:
        for (INT i = 0; i < SheetsUsed; i++) {
            FBeamPass Pass(&Constants, &Section);
            Pass.unk_10 = 0;
            if (Material && Material->IsShaderMaterial()) {
                if (IsDrawnInPass(Material, RI))
                    Material->SetupPass(RI, &Pass);
            } else {
                RI->VirtualSlot50((INT)&Pass, 0);
            }
            Section.FirstIndex += IndicesPerSheet;
        }
        break;
    }
    return NumVisible;
}
