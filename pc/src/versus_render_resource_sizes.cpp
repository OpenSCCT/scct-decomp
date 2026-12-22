// versus_render_resource_sizes.cpp -- sizes and identifiers of the engine's render resources
//
// The classes are not named by the executable, except the null render device and the level. Each
// is named after the vtable its methods stand in. Methods named after an address are not
// identified.
#include "versus_build.h"
#include "unreal_types.h"

typedef unsigned __int64 QWORD;

// The engine packs its structures to four bytes.
#pragma pack(push, 4)

class FRenderResource {
public:
    QWORD UnkFunc_109a51b0();

    BYTE unk_0[0xc];
    QWORD CacheId;
};

// The methods fill slots 1 and 2 of several streams' vtables, among them 0x10c03560.
class FRenderResource_c03560 {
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

class UVertexStream_c09840 {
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

class UVertexStream_c096c8 {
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

class UMeshAnimation {
public:
    INT UnkFunc_109b38e0(INT, INT, INT, INT, INT, INT, INT, INT, INT, INT, INT, INT, INT);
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

// FRenderResource_c03560::GetRevision (slot 1)
INT FRenderResource_c03560::GetRevision()
{
    return Revision;
}

// FRenderResource_c03560::GetStride (slot 2)
INT FRenderResource_c03560::GetStride()
{
    return 0x18;
}

// FRenderResource::UnkFunc_109a51b0 (slot 0) returns the identifier the caches know it by.
QWORD FRenderResource::UnkFunc_109a51b0()
{
    return CacheId;
}

// UVertexStream_c09840::GetSize (slot 23)
INT UVertexStream_c09840::GetSize()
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

// UVertexStream_c096c8::GetSize
INT UVertexStream_c096c8::GetSize()
{
    return Vertices.ArrayNum * 0xc;
}

// UMeshAnimation::UnkFunc_109b38e0 (slot 25)
INT UMeshAnimation::UnkFunc_109b38e0(INT, INT, INT, INT, INT, INT, INT, INT, INT, INT, INT, INT,
                                     INT)
{
    return 0;
}

#pragma pack(pop)
