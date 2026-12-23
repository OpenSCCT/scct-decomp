// actor_render_leaves.cpp -- finds the BSP leaves an actor is drawn in and its ambient colour
#include "actor_render_leaves.h"
#include "../core/array_insert_zeroed.h"
#include "../core/array_add_zeroed.h"

// The glow of the actor on top of the light of its zones.
__forceinline void AActor::UpdateAmbientColor()
{
    BYTE Glow = GetLightingActor()->AmbientGlow;
    if (Glow == 255)
        Glow = (INT)((appSin(Level->TimeSeconds * 8.f) * 0.2f + 0.25f) * 255.f);
    ActorRenderData->AmbientColor = ActorRenderData->ZoneAmbientColor + FColor(Glow, Glow, Glow);
}

// Enters an anti-portal in the list of every zone it is in.
__forceinline void AActor::UpdateAntiPortalZones()
{
    if (DrawType == DT_AntiPortal && AntiPortal) {
        for (INT i = 0; i < Leaves.Num(); i++)
            XLevel->ZoneAntiPortals(XLevel->Model->Leaves(Leaves(i)).iZone).AddUniqueItem(this);
    }
}

// AActor::UpdateRenderLeaves (invented name)
void AActor::UpdateRenderLeaves()
{
    if (bDeleteMe)
        return;

    ActorRenderData->Update();
    if (!ActorRenderData->BoundingBox.IsValid()) {
        Leaves.FArray::Empty(sizeof(INT), Leaves.Num());
        return;
    }

    // The leaves found last time will do while the actor stays inside the box they were found for.
    FBox &Box = ActorRenderData->BoundingBox;
    FBox &LeavesBox = ActorRenderData->LeavesBox;
    if (LeavesBox.IsValid() && FPointBoxIntersection(Box.Min, LeavesBox)
        && FPointBoxIntersection(Box.Max, LeavesBox)) {
        UpdateAmbientColor();
        UpdateAntiPortalZones();
        return;
    }

    if (Physics == PHYS_Rotating) {
        FVector Center, Extents;
        ActorRenderData->BoundingBox.GetCenterAndExtents(Center, Extents);
        ActorRenderData->LeavesBox = FBox(Center, Center);
        ActorRenderData->LeavesBox = ActorRenderData->LeavesBox.ExpandBy(Extents.Size() * 1.2f);
    } else if (Physics == PHYS_None) {
        ActorRenderData->LeavesBox = ActorRenderData->BoundingBox;
    } else {
        ActorRenderData->LeavesBox = ActorRenderData->BoundingBox;
        ActorRenderData->LeavesBox = ActorRenderData->LeavesBox.ExpandBy(LeavesBoxMargin);
    }
    XLevel->Model->GetBoxLeaves(Leaves, ActorRenderData->LeavesBox);

    if (ForcedVisibilityZoneTag != 0) {
        for (INT i = 0; i < Leaves.Num(); i++) {
            if (XLevel->GetZoneActor(XLevel->Model->Leaves(Leaves(i)).iZone)->Tag
                != ForcedVisibilityZoneTag)
                Leaves.FArray::Remove(i--, 1, sizeof(INT));
        }
    }

    FColor ZoneColor(0, 0, 0);
    for (INT i = 0; i < Leaves.Num(); i++) {
        FColor Color = XLevel->GetZoneActor(XLevel->Model->Leaves(Leaves(i)).iZone)->m_RefAmbientColor;
        ZoneColor.R = Max(ZoneColor.R, Color.R);
        ZoneColor.G = Max(ZoneColor.G, Color.G);
        ZoneColor.B = Max(ZoneColor.B, Color.B);
    }
    ActorRenderData->ZoneAmbientColor = ZoneColor;
    UpdateAmbientColor();
    UpdateAntiPortalZones();
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_UpdateRenderLeaves(AActor *Actor)
{
    Actor->UpdateRenderLeaves();
    Escape(Actor);
    Escape((void *)&LeavesBoxMargin);
}
