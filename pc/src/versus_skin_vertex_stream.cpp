// versus_skin_vertex_stream.cpp -- the constructor of a skinned mesh's vertex buffer
//
// The class is not identified. Its vtable is at 0x10c0a020; the skeletal mesh instance and the
// skeletal mesh's model at each level of detail hold one.
#include "versus_primitive_construction.h"

// The next cache identifier; each cached resource takes one.
extern unsigned __int64 GCacheIdCounter;

inline unsigned __int64 MakeCacheId(DWORD Kind)
{
    return GCacheIdCounter++ * 0x100 + Kind;
}

// The engine packs its structures to four bytes.
#pragma pack(push, 4)

class FVertexStream_c0a020 {
public:
    FVertexStream_c0a020();
    virtual void VirtualSlot0();

    INT unk_4;
    INT unk_8;
    unsigned __int64 CacheId;
    INT Revision;
    INT unk_18;
    INT unk_1c;
    TArray<FElement_20> Vertices;
};

#pragma pack(pop)

// FVertexStream_c0a020::FVertexStream_c0a020
FVertexStream_c0a020::FVertexStream_c0a020()
{
    unk_4 = 0;
    unk_8 = 0;
    CacheId = MakeCacheId(0xe1);
    Revision = 1;
    unk_18 = 0;
    unk_1c = 0;
}

// Scaffolding for the link, not part of the unit.
void Driver_VertexStream(void *Storage)
{
    new ((EInternal *)Storage) FVertexStream_c0a020;
}
void Driver_VertexStreamAgain(void **Storage)
{
    new ((EInternal *)Storage[0]) FVertexStream_c0a020;
    new ((EInternal *)Storage[1]) FVertexStream_c0a020;
}
