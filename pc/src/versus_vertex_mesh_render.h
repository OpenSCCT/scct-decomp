// versus_vertex_mesh_render.h -- what drawing a mesh animated by whole vertex frames touches
//
// The mesh layouts extend those of versus_vertex_mesh.h. Actor
// members carry their script names; mesh, instance and scene member names are descriptive.
// Members named unk_<offset> cover ranges these functions do not touch.
#ifndef VERSUS_VERTEX_MESH_RENDER_H
#define VERSUS_VERTEX_MESH_RENDER_H

typedef int INT;
typedef unsigned long DWORD;
typedef DWORD UBOOL;
typedef float FLOAT;
typedef unsigned char BYTE;
typedef unsigned short _WORD;
typedef unsigned short TCHAR;
typedef unsigned int size_t;

typedef unsigned __int64 QWORD;

template <class T> inline T Min(const T A, const T B) { return A <= B ? A : B; }
template <class T> inline T Max(const T A, const T B) { return A >= B ? A : B; }
template <class T> inline T Abs(const T A) { return A >= (T)0 ? A : -A; }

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

struct FCoords;

struct FVector {
    FLOAT X, Y, Z;

    FVector() {}
    FVector(FLOAT InX, FLOAT InY, FLOAT InZ) : X(InX), Y(InY), Z(InZ) {}
    FVector(const FVector &V) : X(V.X), Y(V.Y), Z(V.Z) {}
    FVector operator+(const FVector &V) const { return FVector(X + V.X, Y + V.Y, Z + V.Z); }
    FVector operator*(FLOAT Scale) const { return FVector(X * Scale, Y * Scale, Z * Scale); }
    FVector operator*(const FVector &V) const { return FVector(X * V.X, Y * V.Y, Z * V.Z); }
    FVector operator-() const { return FVector(-X, -Y, -Z); }
    FLOAT operator|(const FVector &V) const { return X * V.X + Y * V.Y + Z * V.Z; }
    FVector &operator+=(const FVector &V) { X += V.X; Y += V.Y; Z += V.Z; return *this; }
    FVector &operator*=(const FVector &V) { X *= V.X; Y *= V.Y; Z *= V.Z; return *this; }
    FVector &operator-=(const FVector &V) { X -= V.X; Y -= V.Y; Z -= V.Z; return *this; }
    FVector TransformPointBy(const FCoords &Coords) const;
    FLOAT GetAbsMax() const;                                // 0x86230
};
inline FVector operator*(FLOAT Scale, const FVector &V)
{
    return FVector(V.X * Scale, V.Y * Scale, V.Z * Scale);
}

struct FPlane : public FVector {
    FLOAT W;

    FPlane() {}
    FPlane(FLOAT InX, FLOAT InY, FLOAT InZ, FLOAT InW) : FVector(InX, InY, InZ), W(InW) {}
    FPlane(const FVector &V, FLOAT InW) : FVector(V), W(InW) {}
};

struct FSphere : public FPlane {
    FSphere() {}
    FSphere(const FVector &V, FLOAT InW) : FPlane(V, InW) {}
};

struct FBox {
    FVector Min;
    FVector Max;
};

struct FRotator {
    INT Pitch, Yaw, Roll;
};

enum ESheerAxis {
    SHEER_None, SHEER_XY, SHEER_XZ, SHEER_YX, SHEER_YZ, SHEER_ZX, SHEER_ZY
};

struct FScale {
    FVector Scale;
    FLOAT SheerRate;
    BYTE SheerAxis;

    FScale(const FVector &InScale, FLOAT InSheerRate, ESheerAxis InSheerAxis)
        : Scale(InScale), SheerRate(InSheerRate), SheerAxis(InSheerAxis) {}
};

struct FCoords {
    FVector Origin, XAxis, YAxis, ZAxis;

    FCoords() {}
    FCoords(const FVector &InOrigin, const FVector &InX, const FVector &InY, const FVector &InZ)
        : Origin(InOrigin), XAxis(InX), YAxis(InY), ZAxis(InZ) {}
    FCoords &operator*=(const FCoords &Coords);             // 0x40ca0
    FCoords &operator*=(const FVector &Point) { Origin -= Point; return *this; }
    FCoords &operator*=(const FRotator &Rot);               // 0x40d90
    FCoords &operator*=(const FScale &Scale);               // 0x86410
    FCoords operator*(const FVector &Point) const;          // 0x862a0
    FCoords operator*(const FRotator &Rot) const;           // 0x40f40
    FCoords operator*(const FScale &Scale) const;           // 0x86360
};

struct FGlobalMath {
    FCoords UnitCoords;

    void SinCos(INT Angle, FLOAT *OutSin, FLOAT *OutCos);   // 0x40950
};
extern FGlobalMath GMath;

struct FMatrix {
    FLOAT M[4][4];

    FMatrix() {}
    FMatrix(const FPlane &InX, const FPlane &InY, const FPlane &InZ, const FPlane &InW); // 0x4fbc0
    FMatrix operator*(const FMatrix &Other) const;          // 0x7b110
    FPlane TransformFPlane(const FPlane &P) const;          // 0x4fe60
};
extern FMatrix GIdentityMatrix;

struct FScaleMatrix : public FMatrix {
    FScaleMatrix(const FVector &Scale);                     // 0x81910
};
struct FRotationMatrix : public FMatrix {
    FRotationMatrix(const FRotator &Rot);                   // 0x81810
};
struct FTranslationMatrix : public FMatrix {
    FTranslationMatrix(const FVector &Delta);               // 0x819b0
};

struct FColor {
    BYTE R, G, B, A;

    FColor() {}
    FColor(BYTE InR, BYTE InG, BYTE InB, BYTE InA) : R(InR), G(InG), B(InB), A(InA) {}
};

template <class T> struct TList {
    T Element;
    TList *Next;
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

// One vertex of a vertex stream.
struct FStreamVertex {
    FVector Position;
    FVector Normal;
    FLOAT U;
    FLOAT V;
};

struct FMeshMaterial {
    DWORD PolyFlags;
    INT TextureIndex;
};

class FVertexStream {
public:
    virtual void VirtualSlot0();
};

class FIndexBuffer {
public:
    virtual void VirtualSlot0();
};

// A list of vertices with a cache identifier.
class FMeshVertexStream : public FVertexStream {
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
class FRawIndexBuffer : public FIndexBuffer {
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

class UMaterial : public UObject {
};

class FRenderInterface;
struct FDynamicLight;

class FRenderInterfaceTarget {
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void SetLight(FRenderInterface *RI, INT Index, FDynamicLight *Light);
    virtual void SetAmbientLight(FRenderInterface *RI, FColor Color);
    virtual void EnableLighting(FRenderInterface *RI, UBOOL Dynamic, UBOOL Static, UBOOL Modulate,
                                UBOOL LightingOnly, FSphere LightSphere);
    virtual void SetTransform(FRenderInterface *RI, INT Type, const FMatrix &Matrix);
    virtual void SetVertexStreams(FRenderInterface *RI, INT Shader, FVertexStream **Streams,
                                  INT NumStreams);
    virtual INT SetDynamicStream(FRenderInterface *RI, INT Index, FVertexStream *Stream);
    virtual void SetMaterial(FRenderInterface *RI, UMaterial *Material, INT Flags);
};

class FRenderInterface {
public:
    virtual void PushState();                               // +0x00
    virtual void PopState();                                // +0x04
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
    virtual void SetProjectorMaterial(UMaterial *Material, INT Flags); // +0x34
    virtual void SetHeatMaterial(INT Flags, UBOOL bSideFade, FLOAT Intensity); // +0x38
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void SetEMFMaterial(BYTE bIsOn, FLOAT Intensity, BYTE PawnState); // +0x48
    virtual void SetEMFOpacity(BYTE bIsOn, FLOAT Opacity, BYTE PawnState);    // +0x4c
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void SetZBias(INT ZBias);                       // +0x58
    virtual void SetIndexBuffer(FIndexBuffer *IndexBuffer, INT BaseVertexIndex); // +0x5c
    virtual INT SetDynamicIndexBuffer(FIndexBuffer *IndexBuffer, INT BaseVertexIndex); // +0x60
    virtual void DrawPrimitive(INT Type, INT FirstIndex, INT NumPrimitives, INT MinIndex,
                               INT MaxIndex);               // +0x64

    BYTE unk_4[0x10 - 0x4];
    INT CurrentPass;                                        // 0x10
    FRenderInterfaceTarget *Target;                         // 0x14

    void EnableLighting(UBOOL Dynamic, UBOOL Static, UBOOL Modulate, UBOOL LightingOnly,
                        FSphere LightSphere)
    {
        Target->EnableLighting(this, Dynamic, Static, Modulate, LightingOnly, LightSphere);
    }
    void SetLight(INT Index, FDynamicLight *Light) { Target->SetLight(this, Index, Light); }
    void SetAmbientLight(FColor Color) { Target->SetAmbientLight(this, Color); }
    void SetTransform(INT Type, const FMatrix &Matrix) { Target->SetTransform(this, Type, Matrix); }
    INT SetDynamicStream(INT Index, FVertexStream *Stream)
    {
        return Target->SetDynamicStream(this, Index, Stream);
    }
    void SetMaterial(UMaterial *Material, INT Flags = 0)
    {
        Target->SetMaterial(this, Material, Flags);
    }
};

class UMesh;

class AActor : public UObject {
public:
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
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual UMaterial *GetSkin(INT Index);                  // +0x98

    BYTE unk_28[0x80 - 0x28];
    FVector Location;                                       // 0x80
    BYTE unk_8c[0xb0 - 0x8c];
    FVector DrawScale3D;                                    // 0xb0
    FVector PrePivot;                                       // 0xbc
    BYTE unk_c8[0xe0 - 0xc8];
    FRotator Rotation;                                      // 0xe0
    BYTE unk_ec[0x108 - 0xec];
    AActor *Base;                                           // 0x108
    BYTE unk_10c[0x1bc - 0x10c];
    UMesh *Mesh;                                            // 0x1bc
    BYTE unk_1c0[0x1d8 - 0x1c0];
    FLOAT LODBias;                                          // 0x1d8
    BYTE unk_1dc[0x228 - 0x1dc];
    INT unk_228;
    BYTE unk_22c[0x23c - 0x22c];
    FLOAT DrawScale;                                        // 0x23c
    TArray<UMaterial *> Skins;                              // 0x240
    BYTE unk_24c[0x2e1 - 0x24c];
    BYTE MaxLights;                                         // 0x2e1
    BYTE unk_2e2[0x2ec - 0x2e2];
    DWORD unk_2ec_0 : 24;                                   // 0x2ec
    DWORD bUnlit : 1;
    DWORD unk_2ec_25 : 3;
    DWORD bUseLightingFromBase : 1;

    // The actor whose lighting properties count. At 0x86200 where it is not inlined.
    AActor *GetLightingActor()
    {
        return bUseLightingFromBase && Base ? Base->GetLightingActor() : this;
    }
};

class APlayerController : public AActor {
public:
    BYTE unk_2f0[0x308 - 0x2f0];
    FLOAT FovAngle;                                         // 0x308
    BYTE unk_30c[0x4fc - 0x30c];
    INT RendMap;                                            // 0x4fc
};

class UViewport : public UObject {
public:
    // Whether the player looks at the scene in the lit mode.
    UBOOL IsLit() const { return Actor && Actor->RendMap == 5; }

    BYTE unk_28[0x30 - 0x28];
    APlayerController *Actor;                               // 0x30
    BYTE unk_34[0xa0 - 0x34];
    INT SizeX;                                              // 0xa0
};

class FSceneNode {
public:
    virtual void VirtualSlot0();

    UViewport *Viewport;                                    // 0x04
    BYTE unk_8[0x114 - 0x8];
    FMatrix WorldToScreen;                                  // 0x114

    FPlane Project(const FVector &Point);                   // 0x112d60
};

struct FDynamicActor {
    AActor *Actor;                                          // 0x00
    BYTE unk_4[0xa8 - 0x4];
    FSphere BoundingSphere;                                 // 0xa8
    FColor AmbientColor;                                    // 0xb8
};

class UMeshInstance;

class UMesh : public UPrimitive {
public:
    virtual UMeshInstance *MeshGetInstance(const AActor *Owner);

    UMeshInstance *DefaultInstance;
};

class ULodMesh : public UMesh {
public:
    INT unk_54;
    INT VertexCount;                                        // 0x58
    TArray<FMeshVert> Verts;                                // 0x5c
    BYTE unk_68[0x74 - 0x68];
    FVector Scale;                                          // 0x74
    FVector Origin;                                         // 0x80
    FRotator RotOrigin;                                     // 0x8c
    TArray<_WORD> FaceLevel;                                // 0x98
    TArray<FMeshFace> Faces;                                // 0xa4
    TArray<_WORD> CollapseWedgeThus;                        // 0xb0
    TArray<FMeshWedge> Wedges;                              // 0xbc
    TArray<FMeshMaterial> Materials;                        // 0xc8
    FLOAT LODStrength;                                      // 0xd4
    FLOAT LODDistanceScale;                                 // 0xd8
    INT LODMinVerts;                                        // 0xdc
    INT unk_e0;
    FLOAT LODZDisplace;                                     // 0xe4
    BYTE unk_e8[0xf4 - 0xe8];
};

// Engine.VertMesh, named by its class registration (RVA 0xa2214). It keeps every animation frame as
// a full list of vertices.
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

class FProjectorRenderInfo;

class UMeshInstance : public UPrimitive {
public:
    virtual AActor *GetActor();
    virtual void VirtualSlot31();
    virtual UMesh *GetMesh();                               // +0x80
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();
    virtual void VirtualSlot62();
    virtual void VirtualSlot63();
    virtual void VirtualSlot64();
    virtual UMaterial *GetMaterial(INT Index, AActor *Owner); // +0x104
    virtual void GetFrame(AActor *Owner, FSceneNode *SceneNode, void *Vertices, INT Stride,
                          INT &VertexCount, INT Task);      // +0x108
    virtual FMatrix MeshToWorld();                          // +0x10c
    virtual void Render(FDynamicActor *DynamicActor, FSceneNode *SceneNode,
                        TList<FDynamicLight *> *Lights,
                        TList<FProjectorRenderInfo *> *Projectors, FRenderInterface *RI);
};

// The instance of a UVertMesh. The class name is made after the mesh.
class UVertMeshInstance : public UMeshInstance {
public:
    virtual void Render(FDynamicActor *DynamicActor, FSceneNode *SceneNode,
                        TList<FDynamicLight *> *Lights,
                        TList<FProjectorRenderInfo *> *Projectors, FRenderInterface *RI);
    virtual void VirtualSlot69();
    virtual void MeshBuildBounds();
    virtual void GetMeshVerts(AActor *Owner, FVector *Out, INT Stride, INT &Count);
    virtual FMatrix MeshToWorld();
    AActor *OwnerActor() { return Owner; }                  // invented accessor

    UVertMesh *Mesh;                                        // +0x50
    AActor *Owner;                                          // +0x54
    BYTE unk_58[0x74 - 0x58];
    UBOOL unk_74;
};

#pragma pack(pop)

#endif
