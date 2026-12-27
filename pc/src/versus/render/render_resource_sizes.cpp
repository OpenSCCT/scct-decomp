// render_resource_sizes.cpp -- sizes and identifiers of the engine's render resources
//
// The classes are not named by the executable, except the null render device and the level. Each
// is named after the vtable its methods stand in. Methods named after an address are not
// identified.
#include "../build.h"
#include "../../unreal_types.h"
#include "../mesh/mesh_animation_data.h"
#include "../core/qword.h"

// The engine packs its structures to four bytes.
#pragma pack(push, 4)

// A stream of skinned vertices. Its GetCacheId also stands in the tables of FSolidColorTexture and
// of the index buffer of the trail emitter, whose ids are at the same offset.
class FSkinVertexStream {
public:
    QWORD GetCacheId();

    BYTE unk_0[0xc];
    QWORD CacheId;
};

// The methods fill slots 1 and 2 of several streams' vtables, among them 0x10c0b340.
class FRainVertexStream {
public:
    INT GetRevision();
    INT GetStride();

    BYTE unk_0[0x18];
    INT Revision;
};

// The streams hold their vertices in an array behind the object header.
class FVertexArray {
public:
    void *Data;
    INT ArrayNum;
    INT ArrayMax;
};

class UVertexBuffer {
public:
    INT GetSize();

    BYTE unk_0[0x38];
    FVertexArray Vertices;
};

class UVertexStream_c097e0 {
public:
    INT GetSize();

    BYTE unk_0[0x38];
    FVertexArray Vertices;
};

class UVertexStream_c09780 {
public:
    INT GetSize();

    BYTE unk_0[0x38];
    FVertexArray Vertices;
};

class UVertexStreamVECTOR {
public:
    INT GetSize();

    BYTE unk_0[0x38];
    FVertexArray Vertices;
};

class UNullRenderDevice {
public:
    void *UnkFunc_1099eb60(INT, INT, INT);
    void *UnkFunc_1099eb70();

    BYTE unk_0[0xb0];
    BYTE unk_b0[0x40];
    BYTE unk_f0[0x4];
};

// UNullRenderDevice::UnkFunc_1099eb60 (slot 35)
void *UNullRenderDevice::UnkFunc_1099eb60(INT, INT, INT)
{
    return &unk_b0;
}

// UNullRenderDevice::UnkFunc_1099eb70 (slot 40)
void *UNullRenderDevice::UnkFunc_1099eb70()
{
    return &unk_f0;
}

// FRainVertexStream::GetRevision (slot 1)
INT FRainVertexStream::GetRevision()
{
    return Revision;
}

// FRainVertexStream::GetStride (slot 2)
INT FRainVertexStream::GetStride()
{
    return 0x18;
}

// FSkinVertexStream::GetCacheId (slot 0) returns the identifier the caches know it by.
QWORD FSkinVertexStream::GetCacheId()
{
    return CacheId;
}

// UVertexBuffer::GetSize (slot 23)
INT UVertexBuffer::GetSize()
{
    return Vertices.ArrayNum * 0x2c;
}

// UVertexStream_c097e0::GetSize
INT UVertexStream_c097e0::GetSize()
{
    return Vertices.ArrayNum * 0x28;
}

// UVertexStream_c09780::GetSize
INT UVertexStream_c09780::GetSize()
{
    return Vertices.ArrayNum * 8;
}

// UVertexStreamVECTOR::GetSize
INT UVertexStreamVECTOR::GetSize()
{
    return Vertices.ArrayNum * 0xc;
}

// UMeshAnimation::VirtualSlot25 (slot 25)
INT UMeshAnimation::VirtualSlot25(INT, INT, INT, INT, INT, INT, INT, INT, INT, INT, INT, INT,
                                     INT)
{
    return 0;
}

#pragma pack(pop)
