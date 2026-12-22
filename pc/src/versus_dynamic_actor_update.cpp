// versus_dynamic_actor_update.cpp -- FDynamicActor::Update, the state kept for a drawn actor (Versus)
#include "versus_dynamic_actor_types.h"

// 0x114c40: FDynamicActor::Update, called when the actor's cached state is out of date
__declspec(noinline) void FDynamicActor::Update()
{
    if (Actor->DrawType == DT_Mesh && Actor->Mesh)
        LocalToWorld = Actor->Mesh->MeshGetInstance(Actor)->MeshToWorld();
    else
        Actor->LocalToWorld(LocalToWorld);
    WorldToLocal = LocalToWorld.Inverse();
    Determinant = LocalToWorld.Determinant();

    if (Actor->DrawType == DT_Particle) {
        AEmitter *Emitter = (AEmitter *)Actor;
        if (Emitter->BoundingBox.IsValid()) {
            BoundingBox = Emitter->BoundingBox;
            BoundingSphere = FSphere(&BoundingBox.Min, 2);
        } else {
            BoundingBox.Reset();
            BoundingBox += Actor->Location;
            BoundingSphere = FSphere(FVector(0.f, 0.f, 0.f), 0.f);
        }
    } else if (Actor->GetPrimitive()) {
        FBox Box = Actor->GetPrimitive()->GetRenderBoundingBox(Actor);
        if (Box.IsValid())
            BoundingBox = Box.TransformBy(LocalToWorld);
        else
            BoundingBox.Init();
        BoundingSphere =
            Actor->GetPrimitive()->GetRenderBoundingSphere(Actor).TransformBy(LocalToWorld);
    } else {
        BoundingBox.Reset();
        BoundingBox += Actor->Location;
    }

    if (Actor->UsesLightBeam && Actor->LightBeamMesh) {
        FBox LightBeamBox = Actor->GetLightBeamBox().TransformBy(LocalToWorld);
        BoundingBox += LightBeamBox;
    }

    SelectionColor = FColor(0, 0, 0, 255);
    bRequiresSorting = ActorRequiresSorting(Actor) || Actor->GlassEffect;
    if (bRequiresSorting) {
        bHasUnsortedMaterials = 0;
        if (Actor->DrawType == DT_StaticMesh && Actor->StaticMesh && !Actor->bStatic) {
            for (INT i = 0; i < Actor->StaticMesh->Materials.Num(); i++) {
                UMaterial *Material = Actor->StaticMesh->GetSkin(Actor, i);
                if (Material && !Material->RequiresSorting()) {
                    bHasUnsortedMaterials = 1;
                    break;
                }
            }
        }
    }

    unk_c8 = Actor->unk_91e90();
    Revision = Actor->RenderRevision;
}

// Scaffolding for the link, not part of the unit.
void Driver_dynamic_actor_update(FDynamicActor *First, FDynamicActor *Second)
{
    First->Update();
    Second->Update();
}
