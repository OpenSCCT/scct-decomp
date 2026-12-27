// bsp_light_streams.cpp -- what the BSP renderer hands to the render interface
//
// The index buffer of a draw list, the vertex layouts of the two dynamic light streams and the
// two light maps drawn with them. Class names are placeholders: each class is known only by its
// vtable.
#include "render_streams.h"
#include "../math/core_math.h"

extern "C" double __cdecl sqrt(double);
#pragma intrinsic(sqrt)

typedef unsigned short WORD;

inline FLOAT Square(FLOAT A) { return A * A; }
template<class T> inline T Min(const T A, const T B) { return A <= B ? A : B; }
template<class T> inline T Max(const T A, const T B) { return A >= B ? A : B; }

// How a vertex component is stored and what it is for. The names are invented after the vertex
// structures the streams fill in.
enum EBspComponentType { BSPT_Float3 = 1, BSPT_Float2 = 2, BSPT_Color = 4 };
enum EBspComponentUse {
    BSPU_Position = 0,
    BSPU_Normal = 1,
    BSPU_Diffuse = 2,
    BSPU_TexCoord0 = 4,
    BSPU_TexCoord1 = 5
};

inline FVertexComponent MakeComponent(EBspComponentType Type, EBspComponentUse Function)
{
    FVertexComponent Component;
    Component.Type = Type;
    Component.Function = Function;
    return Component;
}

// A node of the BSP tree, as far as the index buffer reads it.
struct FBspNode {
    BYTE unk_0[0x52];
    WORD iVertexIndex;
    BYTE unk_54[0x6];
    BYTE NumVertices;
    BYTE unk_5b;
};

struct FBspModel {
    BYTE      unk_0[0x54];
    FBspNode *Nodes;
};

// The nodes one draw list renders.
class FBspNodeList {
public:
    FBspModel *Model;
    INT        SectionIndex;
    INT        NumNodes;
    INT        NumTriangles;
    INT       *Nodes;
};

#pragma pack(push, 4)

// Vtable 0x10c03398.
class FIndexBuffer_14f4a0 : public FIndexBuffer {
public:
    virtual QWORD GetCacheId();
    virtual INT GetRevision();
    virtual INT GetSize();
    virtual void GetContents(void *Dest);

    FBspNodeList    *List;
    unsigned __int64 CacheId;
    WORD             MinIndex;
    WORD             MaxIndex;
};

// Vtable 0x10c033a8.
class FBspLightVertexStream : public FVertexStream {
public:
    virtual QWORD GetCacheId();
    virtual INT GetRevision();
    virtual INT GetStride();
    virtual INT GetSize();
    virtual INT HintDynamic();
    virtual INT UseNPatches();
    virtual void GetStreamData(void *Dest);
    virtual void GetRawStreamData(void **Dest, INT FirstVertex);
    virtual INT GetComponents(FVertexComponent *Components);
};

// Vtable 0x10c03430.
class UnnamedBspSpotlightStream_14ff00 : public FVertexStream {
public:
    virtual QWORD GetCacheId();
    virtual INT GetRevision();
    virtual INT GetStride();
    virtual INT GetSize();
    virtual INT HintDynamic();
    virtual INT UseNPatches();
    virtual void GetStreamData(void *Dest);
    virtual void GetRawStreamData(void **Dest, INT FirstVertex);
    virtual INT GetComponents(FVertexComponent *Components);
};

#pragma pack(pop)

// The square light map of a point light: brightest in the middle, black from the last texel but
// one outwards. Vtable 0x10c03348.
class UnnamedLightMap_10c03348 {
public:
    void GetTextureData(INT MipIndex, void *Dest, INT Stride, DWORD Format, INT ColorKey);

    BYTE unk_0[0xc];
    INT  Size;
};

// The same for the falloff with the root of the distance. Vtable 0x10c033e0.
class UnnamedLightMap_10c033e0 {
public:
    void GetTextureData(INT MipIndex, void *Dest, INT Stride, DWORD Format, INT ColorKey);

    BYTE unk_0[0xc];
    INT  Size;
};

// FIndexBuffer_14f4a0::GetContents
// Writes each node's vertices as a fan of triangles and notes the range they span.
void FIndexBuffer_14f4a0::GetContents(void *Dest)
{
    WORD *Index = (WORD *)Dest;
    for (INT i = 0; i < List->NumNodes; i++) {
        FBspNode &Node = List->Model->Nodes[List->Nodes[i]];
        if (Node.NumVertices > 0) {
            for (INT Vertex = 2; Vertex < Node.NumVertices; Vertex++) {
                *Index++ = Node.iVertexIndex;
                *Index++ = Node.iVertexIndex + Vertex;
                *Index++ = Node.iVertexIndex + Vertex - 1;
            }
            MinIndex = Min(Node.iVertexIndex, MinIndex);
            MaxIndex = Max<WORD>(Node.iVertexIndex + Node.NumVertices - 1, MaxIndex);
        }
    }
}

// UnnamedLightMap_10c03348::GetTextureData
void UnnamedLightMap_10c03348::GetTextureData(INT MipIndex, void *Dest, INT Stride, DWORD Format,
    INT ColorKey)
{
    FColor *Texel = (FColor *)Dest;
    FLOAT Center = (Size - 1) * 0.5f;
    FLOAT Radius = (Size - 2) - Center;
    FColor Black(0, 0, 0, 0);
    for (INT Y = 0; Y < Size; Y++) {
        FLOAT RowSquared = Square(Y - Center);
        for (INT X = 0; X < Size; X++) {
            FLOAT Distance = appSqrt(Square(X - Center) + RowSquared);
            if (Distance < Radius) {
                FLOAT Light = 1.0f - Distance / Radius;
                *Texel = FColor(FPlane(Light * 0.5f, Light * 0.5f, Light * 0.5f, Light));
            } else {
                *Texel = Black;
            }
            Texel++;
        }
    }
}

// UnnamedLightMap_10c033e0::GetTextureData
void UnnamedLightMap_10c033e0::GetTextureData(INT MipIndex, void *Dest, INT Stride, DWORD Format,
    INT ColorKey)
{
    FColor *Texel = (FColor *)Dest;
    FLOAT Center = (Size - 1) * 0.5f;
    FLOAT RadiusSquared = Square((Size - 2) - Center);
    FColor Black(0, 0, 0, 0);
    for (INT Y = 0; Y < Size; Y++) {
        FLOAT RowSquared = Square(Y - Center);
        for (INT X = 0; X < Size; X++) {
            FLOAT DistanceSquared = Square(X - Center) + RowSquared;
            if (DistanceSquared < RadiusSquared) {
                FLOAT Light = 1.0f - appSqrt(DistanceSquared / RadiusSquared);
                *Texel = FColor(FPlane(Light, Light, Light, Light));
            } else {
                *Texel = Black;
            }
            Texel++;
        }
    }
}

// FBspLightVertexStream::GetComponents
INT FBspLightVertexStream::GetComponents(FVertexComponent *Components)
{
    Components[0] = MakeComponent(BSPT_Float3, BSPU_Position);
    Components[1] = MakeComponent(BSPT_Color, BSPU_Diffuse);
    Components[2] = MakeComponent(BSPT_Float2, BSPU_TexCoord0);
    Components[3] = MakeComponent(BSPT_Float2, BSPU_TexCoord1);
    return 4;
}

// UnnamedBspSpotlightStream_14ff00::GetComponents
INT UnnamedBspSpotlightStream_14ff00::GetComponents(FVertexComponent *Components)
{
    Components[0] = MakeComponent(BSPT_Float3, BSPU_Position);
    Components[1] = MakeComponent(BSPT_Float3, BSPU_Normal);
    Components[2] = MakeComponent(BSPT_Float2, BSPU_TexCoord0);
    return 3;
}
