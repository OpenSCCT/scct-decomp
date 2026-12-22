// versus_static_mesh_batch_link.cpp -- what filling a static mesh batch calls, as link context
//
// Never a unit of its own.
#include "versus_static_mesh_batch_streams.h"

FDynamicActor *CreateDynamicActor(AActor *Actor);
void __stdcall RebuildDynamicActor(AActor *Actor);

// FAKEMATCH: the original is AActor::GetActorRenderData (0x90c90), which allocates the render data
// itself; this body has its test, its calls and its result.
__declspec(noinline) FDynamicActor *AActor::GetActorRenderData()
{
    if (!ActorRenderData)
        ActorRenderData = CreateDynamicActor(this);
    if (ActorRenderData->Revision != RenderRevision)
        RebuildDynamicActor(this);
    return ActorRenderData;
}

// Scaffolding for the link.
void Escape(void *);
void Driver_StaticMeshBatchLink(AActor *Actor)
{
    Escape(Actor->GetActorRenderData());
}
