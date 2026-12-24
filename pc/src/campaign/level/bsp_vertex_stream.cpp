// bsp_vertex_stream.cpp -- FBspVertexStream, the corners of the surfaces of a level as a vertex buffer
#include "../render/vertex_streams.h"

// FBspVertexStream::FBspVertexStream
FBspVertexStream::FBspVertexStream()
{
    CacheId = MakeCacheID(GNextCacheId, CID_BspVertexStream);
    Revision = 0;
}

// FBspVertexStream::GetRevision: grows with each change of the corners
INT FBspVertexStream::GetRevision()
{
    return Revision;
}

// FBspVertexStream::GetStride: the size of one corner
INT FBspVertexStream::GetStride()
{
    return sizeof(FBspVertex);
}

// FBspVertexStream::GetSize: the size of all corners
INT FBspVertexStream::GetSize()
{
    return Vertices.Num() * sizeof(FBspVertex);
}

// FBspVertexStream::GetStreamData: copies Count bytes from the byte First on
void FBspVertexStream::GetStreamData(void *Dest, INT First, INT Count)
{
    appMemcpy(Dest, &Vertices(First), Count * sizeof(FBspVertex));
}

// FBspVertexStream::GetRawStreamData: where the corner FirstVertex stands in memory
void FBspVertexStream::GetRawStreamData(void **Dest, INT FirstVertex)
{
    *Dest = &Vertices(FirstVertex);
}
