// particle_pass.h -- what the emitters need to draw their particles through a material
//
// The beams, the sparks and the sprites are drawn in the same way. All names are invented.
#ifndef CAMPAIGN_PARTICLES_PARTICLE_PASS_H
#define CAMPAIGN_PARTICLES_PARTICLE_PASS_H

#include "../actor/controllers.h"
#include "../actor/level_infos.h"
#include "../engine/global_temp_objects.h"
#include "../engine/viewport.h"
#include "../level/level.h"
#include "../materials/shader_materials.h"
#include "../render/render_interface.h"
#include "../render/scene_node.h"
#include "../render/surface_constants.h"
#include "particle_buffers.h"
#include "particle_emitter.h"

// VIEW: part of FSurfaceConstants, to be joined with render/surface_constants.h
struct FParticleConstants : public FSurfaceConstants {
    FParticleConstants();                                                               // 0x1c4940
    void SetLights(void *Lights, FRenderInterface *RI, const FMatrix *LocalToWorld);    // 0x1c4810
};

// The values of APlayerController::RendMap that the emitters know.
enum {
    REN_ThermalVision = 0xa,
    REN_StateVision = 0x27,
    REN_NoParticles = 0x2a
};

// Whether the kind of pass suits how Material mixes with the picture.
__forceinline bool IsBlendedInPass(UMaterial *Material, INT PassType)
{
    return Material->IsTranslucent() == (PassType == 2);
}

// Whether the kind of pass suits how Material fills the depth buffer.
__forceinline bool IsDepthInPass(UMaterial *Material, INT PassType)
{
    return Material->WritesDepth() == (PassType == 1);
}

// Whether Material draws anything in the pass that RI is at.
__forceinline bool IsDrawnInPass(UMaterial *Material, FRenderInterface *RI)
{
    if ((RI->PassKind != 0xb &&
         (IsBlendedInPass(Material, RI->PassType) || IsDepthInPass(Material, RI->PassType))) ||
        (RI->PassKind == 0xb && Material->IsSelfLit()))
        return Material->CastsShadow() || !RI->PassIndex;
    return false;
}

// Whether the actor shows highlights in this pass.
inline bool HasSpecular(AActor *Actor, FRenderInterface *RI)
{
    if (!Actor->bDisableSpecular && RI->VirtualSlot71() != 1)
        return true;
    return false;
}

// Whether the actor mirrors its surroundings in this pass.
inline bool HasEnvironment(AActor *Actor, FRenderInterface *RI, FLevelSceneNode *SceneNode)
{
    if (!Actor->bDisableEnvironment && RI->VirtualSlot71() != 1 &&
        SceneNode->Viewport->Actor->bEnableEnvMapping)
        return true;
    return false;
}

// The actor of a zone, or the level itself.
inline AZoneInfo *GetZoneActor(ULevel *Level, INT iZone)
{
    return Level->Model->Zones && Level->Model->Zones[iZone].ZoneActor
               ? Level->Model->Zones[iZone].ZoneActor
               : (AZoneInfo *)Level->GetLevelInfo();
}

#endif // CAMPAIGN_PARTICLES_PARTICLE_PASS_H
