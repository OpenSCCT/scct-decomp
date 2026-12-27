// skin_vertex_stream.cpp -- FSkinVertexStream, the vertices of a skinned mesh for the renderer
#include "skeletal_mesh.h"
#include "../core/array_free.h"
#include "../object/cache_ids.h"

void appMemcpy(void *Dest, const void *Src, INT Count);

FSkinVertexStream::FSkinVertexStream()
{
    unk_4 = 0;
    Instance = 0;
    CacheId = MakeCacheID(CID_RenderVertices);
    Revision = 1;
    unk_18 = 0;
    bSkinOnDemand = 0;
}

void FSkinVertexStream::GetStreamData(void *Dest)
{
    if (bSkinOnDemand && Instance)
        Instance->SkinVertices((FStreamVertex *)Dest);
    else
        appMemcpy(Dest, Vertices.Data, Vertices.Num() * sizeof(FStreamVertex));
}

void FSkinVertexStream::GetRawStreamData(void **Dest, INT FirstVertex)
{
    if (bSkinOnDemand)
        *Dest = 0;
    else
        *Dest = &Vertices(FirstVertex);
}

INT FSkinVertexStream::GetSize()
{
    if (bSkinOnDemand)
        return Instance->GetVertexCount() * sizeof(FStreamVertex);
    return Vertices.Num() * sizeof(FStreamVertex);
}

// Scaffolding for the link, not part of the units.
inline void *operator new(unsigned int, void *Mem) { return Mem; }

void Driver_SkinVertexStream(void **Storage)
{
    new (Storage[0]) FSkinVertexStream;
    new (Storage[1]) FSkinVertexStream;
    new (Storage[2]) FSkinVertexStream;
}
