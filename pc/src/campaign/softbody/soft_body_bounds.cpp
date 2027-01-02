// soft_body_bounds.cpp -- the box and the sphere around a soft body and everything that hangs on it
#include "../actor/lights.h"
#include "../level/level.h"
#include "../math/app_math.h"
#include "soft_body.h"

// VIEW: part of FDynamicLight, to be joined with render/dynamic_light.h. An actor keeps its light at 0xdc.
struct FFrustumLight {
    BYTE    unk_0[0x9c];
    FVector Corners[8];         // 0x9c: of what a spot light reaches; the near ones have the even numbers
};

// AddActorBounds: grows a box in the space of a body until it holds an actor and half of the way that a spot light
// reaches. The name is invented.
void AddActorBounds(AActor *Actor, FBox &Box, const FMatrix &WorldToLocal)
{
    FMatrix LocalToWorld = Actor->LocalToWorld();
    UPrimitive *Primitive = Actor->GetPrimitive();
    if (Primitive)
        Box += Primitive->GetRenderBoundingBox(Actor).TransformBy(LocalToWorld).TransformBy(WorldToLocal);
    if (Actor->bIsLight && ((ALight *)Actor)->LightEffect >= LE_EPP_Spotlight) {
        FFrustumLight *Light = (FFrustumLight *)Actor->LightingTag;
        if (Light) {
            FVector Origin = WorldToLocal.TransformFVector(Light->Corners[0]);
            Box += (Origin + WorldToLocal.TransformFVector(Light->Corners[1])) * 0.5f;
            Box += (WorldToLocal.TransformFVector(Light->Corners[3]) + Origin) * 0.5f;
            Box += (WorldToLocal.TransformFVector(Light->Corners[5]) + Origin) * 0.5f;
            Box += (WorldToLocal.TransformFVector(Light->Corners[7]) + Origin) * 0.5f;
        }
    }
}

// UESoftBody::UpdateAttachments (slot 51): works out the bounds again from the particles and the attached actors. The
// actor of the body leaves the collision hash while they change. The name is invented.
void UESoftBody::UpdateAttachments()
{
    ULevel *Level = Owner->GetLevel();
    if (Owner->bUseCollision && Level && Level->Hash)
        Level->Hash->RemoveActor(Owner);

    Bounds.Init();
    for (INT i = 0; i < Particles.Num(); i++)
        Bounds += Particles(i).Location;
    BoundingBox = Bounds = Bounds.ExpandBy(Owner->CollisionRadius);

    for (INT i = 0; i < Attachments.Num(); i++) {
        AActor *Actor = Attachments(i).AttachedActor;
        if (Actor) {
            AddActorBounds(Actor, BoundingBox, WorldToLocal);
            for (INT j = 0; j < Actor->Attached.Num(); j++) {
                if (Actor->Attached(j))
                    AddActorBounds(Actor->Attached(j), BoundingBox, WorldToLocal);
            }
        }
    }
    BoundingSphere = FSphere(BoundingBox.GetCenter(), BoundingBox.GetExtent().Size());

    Owner->ClearRenderData();
    if (Owner->bUseCollision && Level && Level->Hash)
        Level->Hash->AddActor(Owner);
}
