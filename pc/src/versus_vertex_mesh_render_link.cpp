// versus_vertex_mesh_render_link.cpp -- what drawing a vertex mesh calls, as link context
//
// Never a unit of its own. The bodies follow the recorded units at the addresses given.
#include "versus_vertex_mesh_render.h"

// FSceneNode::Project (0x112d60)
FPlane FSceneNode::Project(const FVector &Point)
{
    FPlane Result = WorldToScreen.TransformFPlane(FPlane(Point, 1.f));
    FLOAT RHW = 1.f / Result.W;
    return FPlane(Result.X * RHW, Result.Y * RHW, Result.Z * RHW, Result.W);
}

extern unsigned __int64 GCacheIdCounter;

// FRawIndexBuffer::FRawIndexBuffer (0x1126e0)
FRawIndexBuffer::FRawIndexBuffer()
{
    CacheId = GCacheIdCounter++ * 0x100 + 0xe2;
    Revision = 0;
}

// AActor::GetLightingActor (0x86200) keeps the ordinary convention, as does FVector::GetAbsMax.
AActor *(AActor::*GLightExport)() = &AActor::GetLightingActor;
