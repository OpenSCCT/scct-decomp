// versus_static_mesh_construction_link.cpp -- the constructors of a static mesh's streams
//
// Context for the link, never a unit of its own. The bodies follow the recorded units.
#include "versus_static_mesh_construction.h"

// 0xcda60
FStaticMeshVertexStream::FStaticMeshVertexStream() : CacheId(MakeCacheId(0xe1)), Revision(0) {}

// 0x1128d0
FRawColorStream::FRawColorStream() : CacheId(MakeCacheId(0xe1)), Revision(0) {}

// 0x1126e0
FRawIndexBuffer::FRawIndexBuffer() : CacheId(MakeCacheId(0xe2)), Revision(0) {}
