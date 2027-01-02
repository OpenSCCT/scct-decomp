// surface_lights.h -- which lights reach a surface of the level
#ifndef CAMPAIGN_RENDER_SURFACE_LIGHTS_H
#define CAMPAIGN_RENDER_SURFACE_LIGHTS_H

#include "../actor/light_views.h"
#include "level_render_state.h"

// Values of APlayerController::RendMap. The names say what the renderer does with them.
enum { REN_Heat = 10, REN_37 = 0x25, REN_42 = 0x2a };

// VIEW: part of FBspSurf, to be joined with level/model.h
class FSurfaceLightSets {
public:
    DWORD GetLightSets() const;                                 // 0x214fc0, the name is invented
};

// Whether the surface and the light belong to different sets, and the surface does not name the light. The name is
// invented.
__forceinline bool IsExcludedBySet(const ALight *Actor, DWORD SurfSets, bool bAllSets, UObject **SurfLights)
{
    bool bExcluded = false;
    if (!bAllSets)
        bExcluded = !(GLightSetMasks[Actor->LightSet] & SurfSets);
    if (bExcluded && SurfLights)
        for (DWORD j = 0; j < 4; j++)
            if (Actor == SurfLights[j])
                return false;
    return bExcluded;
}

// The lights that a surface names, or null when it names none or the view does not ask for them. The name is invented.
__forceinline UObject **GetSurfaceLights(FLevelRenderState *State, FBspSurf &Surf, FDynamicLight *Light)
{
    UObject **Result = 0;
    if (State->SceneNode->Viewport->Actor->RendMap != REN_Heat &&
        State->SceneNode->Viewport->Actor->RendMap != REN_42 &&
        !State->SceneNode->Viewport->unk_f8 && Light->Actor->LightEffect >= LE_EPP_Omni)
        for (DWORD j = 0; j < 4; j++)
            if (Surf.Lights[j]) {
                Result = Surf.Lights;
                break;
            }
    return Result;
}

#endif // CAMPAIGN_RENDER_SURFACE_LIGHTS_H
