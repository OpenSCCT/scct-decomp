// spot_light_on_surface.cpp -- whether one of the spot lights found for a surface belongs to a given actor
#include "surface_lights.h"

// What the search needs to know of a surface. The name is invented.
struct FSurfaceKey {
    INT iSurf;
    INT unk_4;
    INT unk_8;
    INT iZone;
};

// Whether the spot light of an actor is in the list of a surface and may light it: the light is forced, or its zones,
// its set and the surface's own list allow it. The name is invented.
bool IsSpotLightOnSurface(FLevelRenderState *State, FLevelSceneNode *SceneNode, FSurfaceKey *Key, ALight *Actor)
{
    for (TList<FDynamicLight *> *List = State->SpotSurfLights[Key->iSurf]; List; List = List->Next)
        if (List->Element->Actor == Actor) {
            FBspSurf &Surf = SceneNode->Model->Surfs(Key->iSurf);
            UObject **SurfLights = GetSurfaceLights(State, Surf, List->Element);
            return List->Element->Actor->bForceLightInclusion ||
                (!((ALightView *)List->Element->Actor)->IsExcluded(Key->iZone, (ALight **)SurfLights) &&
                 !IsExcludedBySet(List->Element->Actor, ((FSurfaceLightSets *)&Surf)->GetLightSets(),
                                  SceneNode->Viewport->Actor->RendMap == REN_Heat, SurfLights) &&
                 0x40 != (Surf.unk_58 & 0x40));
        }
    return false;
}
