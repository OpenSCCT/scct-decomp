// skin_stream_data.cpp -- how the vertices of a skeletal mesh are handed to the device
//
// The names are those of the same class of Versus (render/vertex_stream_data.cpp), where they are invented.
#include "skeletal_views.h"
#include "../core/app_memory.h"

// FSkinVertexStream::GetNumVertices
INT FSkinVertexStream::GetNumVertices()
{
    return bLimited ? Min(Vertices.Num(), VertexLimit) : Vertices.Num();
}

// FSkinVertexStream::LimitVertices: a negative count takes the limit away. Returns how many are used from now on.
INT FSkinVertexStream::LimitVertices(INT Count)
{
    if (Count >= 0) {
        VertexLimit = Min(Count, Vertices.Num());
        bLimited = 1;
        return VertexLimit;
    }
    VertexLimit = 0;
    bLimited = 0;
    return Vertices.Num();
}

// FSkinVertexStream::GetStreamData
void FSkinVertexStream::GetStreamData(void *Dest, INT First, INT Count)
{
    appMemcpy(Dest, &Vertices(First), Count * sizeof(FSkinVertex));
}

// FSkinVertexStream::GetRawStreamData
void FSkinVertexStream::GetRawStreamData(void **Dest, INT FirstVertex)
{
    *Dest = &Vertices(FirstVertex);
}

// operator<<: the triangles that an instance draws in place of a section
FArchive &operator<<(FArchive &Ar, FSkinStream &Stream)
{
    return Ar << Stream.unk_0 << Stream.unk_2 << Stream.IndexBuffer;
}
