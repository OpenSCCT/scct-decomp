// versus_vertex_mesh.h -- meshes animated by whole vertex frames, and their instances
//
// The layout is read from the retail code of the mesh classes (constructors, destructors and the
// functions in versus_vertex_mesh_*.cpp). Member names describe how the code uses each member; the
// ones without a use are named by offset.
#ifndef VERSUS_VERTEX_MESH_H
#define VERSUS_VERTEX_MESH_H

typedef int INT;
typedef unsigned long DWORD;
typedef DWORD UBOOL;
typedef float FLOAT;
typedef unsigned char BYTE;
typedef unsigned short _WORD;
typedef unsigned short TCHAR;
typedef unsigned int size_t;

// The engine packs its structures to four bytes.
#pragma pack(push, 4)

class FMalloc {
public:
    virtual void *Malloc(DWORD Count, const TCHAR *Tag);
    virtual void *Realloc(void *Original, DWORD Count, const TCHAR *Tag);
    virtual void Free(void *Original);
};
extern FMalloc *GMalloc;

class FArray {
public:
    FArray() : Data(0), ArrayNum(0), ArrayMax(0) {}
    ~FArray()
    {
        if (Data) {
            GMalloc->Free(Data);
            Data = 0;
        }
        ArrayNum = ArrayMax = 0;
    }
    INT Num() const { return ArrayNum; }
    INT Add(INT Count, INT ElementSize);
    INT AddZeroed(INT ElementSize, INT Count);
    void Remove(INT Index, INT Count, INT ElementSize);
    void Empty(INT ElementSize, INT Slack);

    void *Data;
    INT ArrayNum;
    INT ArrayMax;
};

template <class T> class TArray : public FArray {
public:
    TArray() {}
    ~TArray() { FArray::Remove(0, ArrayNum, sizeof(T)); }
    T &operator()(INT i) { return ((T *)Data)[i]; }
    const T &operator()(INT i) const { return ((T *)Data)[i]; }
    INT Add(INT Count = 1) { return FArray::Add(Count, sizeof(T)); }
    INT AddZeroed(INT Count = 1) { return FArray::AddZeroed(sizeof(T), Count); }
    void Empty(INT Slack = 0) { FArray::Empty(sizeof(T), Slack); }
    INT AddItem(const T &Item)
    {
        INT Index = Add();
        (*this)(Index) = Item;
        return Index;
    }
};
template <class T> inline void *operator new(size_t Size, TArray<T> &Array)
{
    INT Index = Array.FArray::Add(1, sizeof(T));
    return &Array(Index);
}

struct FVector {
    FLOAT X, Y, Z;

    FVector() {}
    FVector(FLOAT InX, FLOAT InY, FLOAT InZ) : X(InX), Y(InY), Z(InZ) {}
    FVector(const FVector &V) : X(V.X), Y(V.Y), Z(V.Z) {}
};
extern const FVector &GMath_Zero;
extern const FVector &GMath_UnitX;

struct FPlane : public FVector {
    FLOAT W;

    FPlane() {}
    FPlane(FLOAT InX, FLOAT InY, FLOAT InZ, FLOAT InW) : FVector(InX, InY, InZ), W(InW) {}
    FPlane(const FVector &V, FLOAT InW) : FVector(V), W(InW) {}
};

// A box is empty while Min.X - Max.X is one.
struct FBox {
    FVector Min;
    FVector Max;

    FBox(const FVector *Points, INT Count) : Min(GMath_UnitX), Max(GMath_Zero)
    {
        for (INT i = 0; i < Count; i++)
            *this += Points[i];
    }
    FBox &operator+=(const FVector &Other);
};

struct FSphere : public FPlane {
    FSphere() {}
    FSphere(const FVector &V, FLOAT InW) : FPlane(V, InW) {}
    FSphere(const FVector *Points, INT Count);
};

struct FRotator {
    INT Pitch, Yaw, Roll;
};

// A vertex packed into four bytes.
struct FMeshVert {
    INT X : 11;
    INT Y : 11;
    INT Z : 10;

    FVector Vector() const { return FVector(X, Y, Z); }
};

// One corner of a triangle.
struct FMeshWedge {
    _WORD VertexIndex;
    FLOAT U;
    FLOAT V;
};

// One triangle: three wedges and a material.
struct FMeshFace {
    _WORD WedgeIndex[3];
    _WORD MaterialIndex;
};

struct FMeshMaterial {
    DWORD PolyFlags;
    INT TextureIndex;
};

// One vertex of a vertex stream.
struct FStreamVertex {
    FVector Position;
    FVector Normal;
    FLOAT U;
    FLOAT V;
};

// A list of vertices with a cache identifier.
class FMeshVertexStream {
public:
    FMeshVertexStream();
    virtual void VirtualSlot0();

    INT unk_4;
    TArray<FStreamVertex> Vertices;
    unsigned __int64 CacheId;
    INT Revision;
    INT unk_20;
    INT unk_24;
    INT unk_28;
};

// A list of 16-bit indices with a cache identifier.
class FRawIndexBuffer {
public:
    FRawIndexBuffer();
    virtual void VirtualSlot0();

    TArray<_WORD> Indices;
    unsigned __int64 CacheId;
    INT Revision;
};

// A run of triangles drawn with one material.
struct FSmoothSection {
    FSmoothSection();

    _WORD MaterialIndex;
    _WORD FirstIndex;
    _WORD MinIndex;
    _WORD MaxIndex;
    _WORD unk_8[3];
    _WORD FirstFace;
    _WORD NumFaces;
    FMeshVertexStream VertexStream;
    FRawIndexBuffer IndexBuffer;
};

class UObject {
public:
    virtual ~UObject();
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

    BYTE unk_4[0x28 - 0x4];
};

class UPrimitive : public UObject {
public:
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();

    FBox BoundingBox;
    FSphere BoundingSphere;
};

class AActor;
class UMeshInstance;

class UMesh : public UPrimitive {
public:
    virtual UMeshInstance *MeshGetInstance(const AActor *Owner);

    UMeshInstance *DefaultInstance;
};

class ULodMesh : public UMesh {
public:
    INT unk_54;
    INT VertexCount;
    TArray<FMeshVert> Verts;
    BYTE unk_68[0x74 - 0x68];
    FVector Scale;
    FVector Origin;
    FRotator RotOrigin;
    TArray<_WORD> FaceLevel;
    TArray<FMeshFace> Faces;
    TArray<_WORD> CollapseWedgeThus;
    TArray<FMeshWedge> Wedges;
    TArray<FMeshMaterial> Materials;
    FLOAT LodStrength;
    FLOAT LodScale;
    INT LodMinVerts;
    INT unk_e0;
    FLOAT LodDistanceOffset;
    BYTE unk_e8[0xf4 - 0xe8];
};

// Retail names no class for this mesh; the functions that use it keep every animation frame as a
// full list of vertices.
class UVertMesh : public ULodMesh {
public:
    INT BuildSections();

    BYTE unk_f4[0x124 - 0xf4];
    TArray<FBox> BoundingBoxes;
    TArray<FSphere> BoundingSpheres;
    INT FrameVerts;
    INT AnimFrames;
    FMeshVertexStream VertexStream;
    BYTE unk_170[0x190 - 0x170];
    TArray<FSmoothSection> Sections;
};

class UMeshInstance : public UPrimitive {
public:
    virtual AActor *GetActor();
    virtual void VirtualSlot31();
    virtual UMesh *GetMesh();
};

class ULodMeshInstance : public UMeshInstance {
};

class UVertMeshInstance : public ULodMeshInstance {
public:
    void MeshBuildBounds();
};

#pragma pack(pop)

#endif
