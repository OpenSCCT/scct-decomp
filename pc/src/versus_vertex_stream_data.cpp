// versus_vertex_stream_data.cpp -- how vertex mesh and sprite particle streams deliver their data
//
// The class names are invented; versus_mesh_class_constructors.cpp and
// versus_sprite_emitter_render.cpp build the same objects. The slot names are those of
// versus_render_streams.h, GetNumVertices and LimitVertices excepted, which are invented too.
#include "versus_static_mesh_arrays.h"
#include "versus_render_streams.h"

void appMemcpy(void *Dest, const void *Src, INT Count);    // 0x40a0

template <class T> inline T Min(const T A, const T B) { return (A <= B) ? A : B; }

struct FVector { FLOAT X, Y, Z; };

struct FStreamVertex {
    FVector Position;
    FVector Normal;
    FLOAT U, V;
};
struct FSpriteParticleVertex {
    FVector Position;
    DWORD Color;
    FLOAT Coordinates[4];
};

enum { CT_Float3 = 1, CT_Float2 = 2, CT_Color = 4 };
enum { FVF_Position = 0, FVF_Diffuse = 2, FVF_TexCoord0 = 4, FVF_TexCoord1 = 5 };

#pragma pack(push, 4)
// The vertices of a vertex mesh. A caller may limit how many are sent.
class FMeshVertexStream : public FVertexStream {
public:
    virtual void GetStreamData(void *Dest);
    virtual void GetRawStreamData(void **Dest, INT FirstVertex);
    virtual INT GetNumVertices();
    virtual INT LimitVertices(INT Count);

    INT unk_4;
    TArray<FStreamVertex> Vertices;
    unsigned __int64 CacheId;
    INT Revision;
    UBOOL bLimited;                     // +0x20
    INT unk_24;
    INT VertexLimit;                    // +0x28
};

class FSpriteVertexStream : public FVertexStream {
public:
    virtual INT GetComponents(FVertexComponent *Components);
    virtual void GetStreamData(void *Dest);

    TArray<FSpriteParticleVertex> Vertices;
    unsigned __int64 CacheId;
};

class USpriteEmitter {
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5();
    virtual void VirtualSlot6();
    virtual void VirtualSlot7();
    virtual void VirtualSlot8();
    virtual void VirtualSlot9();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual INT FillVertexBuffer(FSpriteParticleVertex *Vertices, class FLevelSceneNode *SceneNode); // slot 32, 0x86e70
};

class FSpriteParticleVertexStream : public FSpriteVertexStream {
public:
    virtual void GetStreamData(void *Dest);

    USpriteEmitter *Emitter;
    INT NumParticles;
    class FLevelSceneNode *SceneNode;
};
#pragma pack(pop)

class FSpriteParticleIndexBuffer : public FIndexBuffer {
public:
    virtual void GetContents(void *Dest);

    INT NumParticles;
};

// FMeshVertexStream::GetStreamData
void FMeshVertexStream::GetStreamData(void *Dest)
{
    appMemcpy(Dest, &Vertices(0), GetNumVertices() * sizeof(FStreamVertex));
}

// FMeshVertexStream::GetRawStreamData
void FMeshVertexStream::GetRawStreamData(void **Dest, INT FirstVertex)
{
    *Dest = &Vertices(FirstVertex);
}

// FMeshVertexStream::GetNumVertices
INT FMeshVertexStream::GetNumVertices()
{
    return bLimited ? Min(Vertices.Num(), VertexLimit) : Vertices.Num();
}

// FMeshVertexStream::LimitVertices: sends at most Count vertices, or all of them again when Count
// is negative.
INT FMeshVertexStream::LimitVertices(INT Count)
{
    if (Count >= 0) {
        VertexLimit = Count > Vertices.Num() ? Vertices.Num() : Count;
        bLimited = 1;
        return VertexLimit;
    }
    VertexLimit = 0;
    bLimited = 0;
    return Vertices.Num();
}

// FSpriteParticleVertexStream::GetStreamData
void FSpriteParticleVertexStream::GetStreamData(void *Dest)
{
    Emitter->FillVertexBuffer((FSpriteParticleVertex *)Dest, SceneNode);
}

// FSpriteParticleIndexBuffer::GetContents: two triangles for each particle's four corners.
void FSpriteParticleIndexBuffer::GetContents(void *Dest)
{
    _WORD *Indices = (_WORD *)Dest;
    for (INT i = 0; i < NumParticles; i++) {
        *Indices++ = i * 4 + 0;
        *Indices++ = i * 4 + 1;
        *Indices++ = i * 4 + 2;
        *Indices++ = i * 4 + 2;
        *Indices++ = i * 4 + 1;
        *Indices++ = i * 4 + 3;
    }
}

// FSpriteVertexStream::GetComponents
INT FSpriteVertexStream::GetComponents(FVertexComponent *Components)
{
    Components[0].Type = CT_Float3;
    Components[0].Function = FVF_Position;
    Components[1].Type = CT_Color;
    Components[1].Function = FVF_Diffuse;
    Components[2].Type = CT_Float2;
    Components[2].Function = FVF_TexCoord0;
    Components[3].Type = CT_Float2;
    Components[3].Function = FVF_TexCoord1;
    return 4;
}

// FSpriteVertexStream::GetStreamData
void FSpriteVertexStream::GetStreamData(void *Dest)
{
    appMemcpy(Dest, Vertices.Data, Vertices.Num() * sizeof(FSpriteParticleVertex));
}
