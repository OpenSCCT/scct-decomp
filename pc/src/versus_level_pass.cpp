// versus_level_pass.cpp -- draws one pass over a level's surfaces and actors (Versus)
#include "versus_build.h"
#include "versus_arrays.h"
#include "versus_pawn_action_events.h"
#include "versus_scene_level_types.h"
#include "versus_scene_node_types.h"
#include "versus_scene_model_types.h"
#include "versus_level_render_state.h"
#include "versus_render_transform_target.h"

struct FBspSection {
    BYTE unk_00[0x24];
    DWORD PolyFlags;
    BYTE unk_28[0x38 - 0x28];
};

class FBspDrawList {
public:
    void Render(FLevelSceneNode *SceneNode, FRenderInterface *RI, DWORD Flags);
};

class USubsystem : public UObject {
public:
    virtual ~USubsystem();
    virtual void Tick(FLOAT DeltaTime);
};

class UEngine : public USubsystem {
public:
    BYTE unk_28[0xa4 - 0x28];
    BITFIELD UseSound : 1;
    BITFIELD UseStaticMeshBatching : 1;
};

extern INT GFirstStaticMeshPass;        // 0x10c92290
extern INT GNumStaticMeshPasses;        // 0x10c4757c

// The level passes. The names are invented from what each pass draws.
enum ELevelPass {
    LP_Visible = 0,         // only what the other scene node also draws
    LP_Lit = 1,             // actors with their lights faded
    LP_SectionLights = 3    // surfaces and actors that have a light list of their own
};

// The surface flag that light-friendly sections carry. The name is invented.
enum { PF_LightFriendly = 0x80000 };

inline UBOOL IsLightFriendlySection(const UModel *Model, INT Section)
{
    const FBspSection *Sections = (const FBspSection *)Model->Sections.Data;
    return (Sections[Section].PolyFlags & PF_LightFriendly) != 0;
}

// DrawActor, 0x1371d0 (versus_level_projectors.cpp)
void DrawActor(FLevelRenderState *State, FDynamicActor *Actor, UBOOL UpdateLights, INT Pass);

// DrawLevelPass, 0x13af80
void DrawLevelPass(FLevelRenderState &State, INT Pass, UBOOL LightFriendly,
                   FLevelSceneNode *VisibilityScene)
{
    FRenderInterface *RI = State.RI;
    TList<INT> *SectionList;
    TList<FDynamicActor *> *List;

    RI->PushState();
    RI->TransformTarget->SetTransform(RI, 0, GIdentityMatrix);

    // The BSP sections.
    if (Pass == LP_Visible) {
        if (LightFriendly) {
            for (SectionList = State.SectionList; SectionList; SectionList = SectionList->Next) {
                INT Section = SectionList->Element;
                if (VisibilityScene->IsBspSectionVisible(Section) &&
                    State.SectionProjectors[Section] &&
                    IsLightFriendlySection(State.Model, Section))
                    State.SectionDrawLists[Section]->Render(State.SceneNode, RI, 1);
            }
        } else {
            for (SectionList = State.SectionList; SectionList; SectionList = SectionList->Next) {
                INT Section = SectionList->Element;
                if (VisibilityScene->IsBspSectionVisible(Section) &&
                    State.SectionProjectors[Section] &&
                    !IsLightFriendlySection(State.Model, Section))
                    State.SectionDrawLists[Section]->Render(State.SceneNode, RI, 1);
            }
        }
    } else if (Pass == LP_SectionLights) {
        for (SectionList = State.SectionList; SectionList; SectionList = SectionList->Next) {
            INT Section = SectionList->Element;
            if (State.SectionLights[Section]) {
                State.RI->SetSectionLights(State.SectionLights[Section]);
                State.SectionDrawLists[SectionList->Element]->Render(State.SceneNode, RI, 1);
            }
        }
    } else {
        if (LightFriendly) {
            for (SectionList = State.SectionList; SectionList; SectionList = SectionList->Next) {
                INT Section = SectionList->Element;
                if (State.SectionProjectors[Section] &&
                    IsLightFriendlySection(State.Model, Section))
                    State.SectionDrawLists[Section]->Render(State.SceneNode, RI, 1);
            }
        } else {
            for (SectionList = State.SectionList; SectionList; SectionList = SectionList->Next) {
                INT Section = SectionList->Element;
                if (State.SectionProjectors[Section] &&
                    !IsLightFriendlySection(State.Model, Section))
                    State.SectionDrawLists[Section]->Render(State.SceneNode, RI, 1);
            }
        }
    }

    // The actors.
    if (Pass == LP_Visible) {
        if (LightFriendly) {
            for (List = State.StaticActors; List; List = List->Next) {
                FDynamicActor *Actor = List->Element;
                if (VisibilityScene->IsActorVisible(
                        Actor->Actor, State.Level->Engine->UseStaticMeshBatching == 1))
                    DrawActor(&State, Actor, 0, 1);
            }
            for (List = State.LightFriendlyActors; List; List = List->Next) {
                FDynamicActor *Actor = List->Element;
                if (VisibilityScene->IsActorVisible(
                        Actor->Actor, State.Level->Engine->UseStaticMeshBatching == 1))
                    DrawActor(&State, Actor, 0, 1);
            }
        } else {
            for (List = State.RegularActors; List; List = List->Next) {
                FDynamicActor *Actor = List->Element;
                if (VisibilityScene->IsActorVisible(
                        Actor->Actor, State.Level->Engine->UseStaticMeshBatching == 1))
                    DrawActor(&State, Actor, 0, 1);
            }
            if (State.AdditionalActors) {
                GFirstStaticMeshPass = 0;
                GNumStaticMeshPasses = 1;
                for (List = State.AdditionalActors; List; List = List->Next) {
                    FDynamicActor *Actor = List->Element;
                    if (VisibilityScene->IsActorVisible(
                            Actor->Actor, State.Level->Engine->UseStaticMeshBatching == 1))
                        DrawActor(&State, Actor, 0, 1);
                }
                GNumStaticMeshPasses = 2;
            }
        }
    } else if (Pass == LP_SectionLights) {
        for (List = State.Actors; List; List = List->Next)
            if (List->Element->SectionLights) {
                State.RI->SetSectionLights(List->Element->SectionLights);
                DrawActor(&State, List->Element, 0, 1);
            }
        for (List = State.LightFriendlyActors; List; List = List->Next)
            if (List->Element->SectionLights) {
                State.RI->SetSectionLights(List->Element->SectionLights);
                DrawActor(&State, List->Element, 0, 1);
            }
        for (List = State.RegularActors; List; List = List->Next)
            if (List->Element->SectionLights) {
                State.RI->SetSectionLights(List->Element->SectionLights);
                DrawActor(&State, List->Element, 0, 1);
            }
    } else if (Pass == LP_Lit) {
        if (LightFriendly) {
            for (List = State.LightFriendlyActors; List; List = List->Next)
                DrawActor(&State, List->Element, 1, 1);
        } else {
            for (List = State.RegularActors; List; List = List->Next)
                DrawActor(&State, List->Element, 1, 1);
            if (State.AdditionalActors) {
                GFirstStaticMeshPass = 0;
                GNumStaticMeshPasses = 1;
                for (List = State.AdditionalActors; List; List = List->Next)
                    DrawActor(&State, List->Element, 1, 1);
                GNumStaticMeshPasses = 2;
            }
        }
    } else {
        for (List = State.RegularActors; List; List = List->Next)
            DrawActor(&State, List->Element, 0, 1);
        if (State.AdditionalActors) {
            GFirstStaticMeshPass = 0;
            GNumStaticMeshPasses = 1;
            for (List = State.AdditionalActors; List; List = List->Next)
                DrawActor(&State, List->Element, 0, 1);
            GNumStaticMeshPasses = 2;
        }
    }

    RI->PopState();
}

void Escape(void *);

// Scaffolding for the link, not part of the unit. The double makes the linker align the stack
// here and pad the functions below, as retail's are padded.
void Driver_LevelPass(FLevelRenderState *State, UBOOL LightFriendly, INT Pass,
                      FLevelSceneNode *Scene)
{
    double Time;
    Escape(&Time);
    for (INT i = 0; i < 4; i++) {
        DrawLevelPass(State[i], 0, 1, Scene);
        DrawLevelPass(State[i], 1, 0, 0);
        Escape(State);
    }
    DrawLevelPass(State[0], 1, 0, 0);
    DrawLevelPass(State[1], Pass, LightFriendly, Scene);
    Escape(&Time);
    DrawLevelPass(State[2], 2, 0, 0);
    DrawLevelPass(State[3], 3, 0, 0);
}
