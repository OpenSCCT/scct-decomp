// scene_lists.cpp -- small helpers of the lists that a scene is drawn from
//
// All names are invented.
#include "scene_drawing.h"

// IsHiddenFromView -- whether an actor is left out of a view that does not look from behind
UBOOL IsHiddenFromView(FLevelSceneNode *SceneNode, AActor *Actor)
{
    if (!SceneNode->Viewport->Actor->bForceFoggingFromCameraPos && ((FActorRenderSlots *)Actor)->IsHiddenInOwnView()) {
        return 1;
    }
    return 0;
}

// CompareDistance -- sorts actors by how far away they are
INT CompareDistance(const void *A, const void *B)
{
    FLOAT DistanceA = (*(FDynamicActor **)A)->Distance;
    FLOAT DistanceB = (*(FDynamicActor **)B)->Distance;
    if (DistanceA > DistanceB) {
        return 1;
    }
    if (DistanceA < DistanceB) {
        return -1;
    }
    return 0;
}

// NumberShadowLights -- gives the lights of a list their shadow maps, the last light first. Only three get one.
void NumberShadowLights(TList<FDynamicLight *> *List, INT *NextIndex)
{
    if (List) {
        if (List->Next) {
            NumberShadowLights(List->Next, NextIndex);
        }
        if (List->Element->ShadowIndex == SHADOW_Unsorted) {
            List->Element->ShadowIndex = *NextIndex;
            if (*NextIndex == SHADOW_Last || *NextIndex == SHADOW_None) {
                *NextIndex = SHADOW_None;
            } else {
                (*NextIndex)++;
            }
        }
    }
}

// ClearDrawnFlags -- takes the mark of DrawLitLists from the actors of the main list
void ClearDrawnFlags(FLevelRenderState *State)
{
    for (TList<FDynamicActor *> *Link = State->unk_8ec; Link; Link = Link->Next) {
        Link->Element->bDrawnForLight = 0;
    }
}

// MarkSelectedLights -- marks the actors that a light reaches, or the lights that reach a selected actor
void MarkSelectedLights(FDynamicActor *DynamicActor, ALight *LightActor)
{
    if (DynamicActor->Actor && DynamicActor->Actor->StaticMesh) {
        TList<FDynamicLight *> *Light;
        for (Light = DynamicActor->SpotLights; Light; Light = Light->Next) {
            if (LightActor) {
                if (Light->Element->Actor == LightActor) {
                    DynamicActor->Actor->bEdSelectedInLight = 1;
                }
            } else if (DynamicActor->Actor->bSelected) {
                Light->Element->Actor->bEdSelectedInLight = 1;
            }
        }
        for (Light = DynamicActor->OmniLights; Light; Light = Light->Next) {
            if (LightActor) {
                if (Light->Element->Actor == LightActor) {
                    DynamicActor->Actor->bEdSelectedInLight = 1;
                }
            } else if (DynamicActor->Actor->bSelected) {
                Light->Element->Actor->bEdSelectedInLight = 1;
            }
        }
    }
}

// MarkSurfaceLights -- marks the lights that reach a selected surface
void MarkSurfaceLights(FBspSurf *Surf, TList<FDynamicLight *> *Lights)
{
    if (Surf->PolyFlags & PF_Selected) {
        for (TList<FDynamicLight *> *Light = Lights; Light; Light = Light->Next) {
            Light->Element->Actor->bEdSelectedInLight = 1;
        }
    }
}

// MarkListLights -- the same for a list of actors or for a list of their numbers
void MarkListLights(FLevelRenderState *State, TList<FDynamicActor *> *Actors, TList<INT> *ActorIndices,
                    ALight *LightActor)
{
    if (Actors) {
        for (; Actors; Actors = Actors->Next) {
            MarkSelectedLights(Actors->Element, LightActor);
        }
    } else {
        for (; ActorIndices; ActorIndices = ActorIndices->Next) {
            MarkSelectedLights(State->DynamicActors[ActorIndices->Element], LightActor);
        }
    }
}
