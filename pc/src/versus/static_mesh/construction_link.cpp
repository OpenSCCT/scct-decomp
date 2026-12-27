// construction_link.cpp -- the constructors of a static mesh's streams
//
// Context for the link, never a unit of its own. The bodies follow the recorded units.
#include "construction.h"

// 0xcda60
FStaticMeshVertexStream::FStaticMeshVertexStream() : CacheId(MakeCacheID(CID_RenderVertices)), Revision(0) {}

// 0x1128d0
FRawColorStream::FRawColorStream() : CacheId(MakeCacheID(CID_RenderVertices)), Revision(0) {}

// 0x1126e0
FRawIndexBuffer::FRawIndexBuffer() : CacheId(MakeCacheID(CID_RenderIndices)), Revision(0) {}
