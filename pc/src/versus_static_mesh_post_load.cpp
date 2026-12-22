// versus_static_mesh_post_load.cpp -- upgrading a static mesh saved by an older build
typedef unsigned char BYTE;
typedef unsigned short _WORD;
typedef unsigned short TCHAR;
typedef int INT;
typedef unsigned long DWORD;
typedef float FLOAT;

class FMalloc;
extern FMalloc *GMalloc;

enum { INDEX_NONE = -1 };

class FArray {
public:
    INT Num() const { return ArrayNum; }
    INT Add(INT Count, INT ElementSize);

    void *Data;
    INT   ArrayNum;
    INT   ArrayMax;
};

template <class T> class TArray : public FArray {
public:
    T &operator()(INT i) { return ((T *)Data)[i]; }
};

template <class T> inline void *operator new(unsigned int, TArray<T> &Array)
{
    INT Index = Array.FArray::Add(1, sizeof(T));
    return &Array(Index);
}

class FArchive;

class FLazyLoader {
public:
    virtual void Load() = 0;
    virtual void Unload() = 0;

    FArchive *SavedAr;
    INT       SavedPos;
};

template <class T> class TLazyArray : public FLazyLoader, public TArray<T> {
public:
    virtual void Load();
    virtual void Unload();
};

struct FVector {
    FVector() {}
    FLOAT X, Y, Z;
};

struct FColor {
    FColor() {}
    FColor(BYTE InR, BYTE InG, BYTE InB, BYTE InA) : B(InB), G(InG), R(InR), A(InA) {}
    BYTE B, G, R, A;
};

struct FStaticMeshUV {
    FLOAT U, V;
};

class UMaterial;

struct FStaticMeshTriangle {
    FStaticMeshTriangle() {}

    FVector       Vertices[3];
    FStaticMeshUV UVs[3][8];
    FColor        Colors[3];
    INT           MaterialIndex;
    DWORD         SmoothingMask;
    INT           NumUVs;
    UMaterial    *LegacyMaterial; // 0xfc
    DWORD         unk_100;
};

struct FStaticMeshSection {
    UMaterial *LegacyMaterial;
    INT        bStrip;
    _WORD      FirstIndex;
    _WORD      MinVertexIndex;
    _WORD      MaxVertexIndex;
    _WORD      NumTriangles;
    _WORD      NumPrimitives;
    _WORD      LegacyFirstIndex;
};

struct FStaticMeshMaterial {
    FStaticMeshMaterial(UMaterial *InMaterial)
        : Material(InMaterial), bEnableCollision(1), bEnableCollisionForShadow(1)
    {
    }

    UMaterial *Material;
    INT        bEnableCollision;
    INT        bEnableCollisionForShadow;
};

// The vertex layout of old packages.
struct FLegacyMeshVertex {
    FVector       Position;
    BYTE          unk_0c[0x10];
    FStaticMeshUV UV;
    BYTE          unk_24[0x8];
};

// The render data objects of old packages.
class ULegacyVertexBuffer {
public:
    BYTE                      unk_00[0x38];
    TArray<FLegacyMeshVertex> Vertices;
};

class ULegacyIndexBuffer {
public:
    BYTE           unk_00[0x2c];
    TArray<_WORD>  Indices;
};

// UObject::ObjectFlags bits, by the names their tests and error messages suggest.
enum {
    RF_PerObjectLocalized = 0x00000100,
    RF_DebugPostLoad = 0x20000000
};

class UObject {
public:
    virtual void PostLoad();
    void LoadLocalized();

    BYTE  unk_04[0x18];
    DWORD ObjectFlags; // 0x1c
};

inline void UObject::PostLoad()
{
    ObjectFlags |= RF_DebugPostLoad;
    if (ObjectFlags & RF_PerObjectLocalized)
        LoadLocalized();
}

class UStaticMesh : public UObject {
public:
    virtual void PostLoad();

    BYTE                            unk_20[0x30];
    TArray<FStaticMeshSection>      Sections;           // 0x50
    BYTE                            unk_5c[0x80];
    TArray<FStaticMeshMaterial>     Materials;          // 0xdc
    BYTE                            unk_e8[0x64];
    TLazyArray<FStaticMeshTriangle> RawTriangles;       // 0x14c
    BYTE                            unk_164[0x18];
    INT                             InternalVersion;    // 0x17c
    ULegacyVertexBuffer            *LegacyVertexBuffer; // 0x180
    ULegacyIndexBuffer             *LegacyIndexBuffer;  // 0x184
    UObject                        *unk_188;
};

// UStaticMesh::PostLoad (0xcbc70)
void UStaticMesh::PostLoad()
{
    UObject::PostLoad();

    if (InternalVersion == INDEX_NONE) {
        if (!RawTriangles.Num())
            RawTriangles.Load();

        // Rebuild the triangle list from the old render data.
        for (INT SectionIndex = 0; SectionIndex < Sections.Num(); SectionIndex++) {
            FStaticMeshSection &Section = Sections(SectionIndex);
            if (Section.bStrip) {
                for (INT i = 0; i < Section.NumPrimitives; i++) {
                    INT Corner[3];
                    if (i & 1) {
                        Corner[0] = LegacyIndexBuffer->Indices(Section.LegacyFirstIndex + i + 1);
                        Corner[1] = LegacyIndexBuffer->Indices(Section.LegacyFirstIndex + i);
                        Corner[2] = LegacyIndexBuffer->Indices(Section.LegacyFirstIndex + i + 2);
                    } else {
                        Corner[0] = LegacyIndexBuffer->Indices(Section.LegacyFirstIndex + i);
                        Corner[1] = LegacyIndexBuffer->Indices(Section.LegacyFirstIndex + i + 1);
                        Corner[2] = LegacyIndexBuffer->Indices(Section.LegacyFirstIndex + i + 2);
                    }
                    if (Corner[0] == Corner[1] || Corner[1] == Corner[2] || Corner[0] == Corner[2])
                        continue;

                    TArray<FStaticMeshTriangle> &Triangles = RawTriangles;
                    FStaticMeshTriangle *Triangle =
                        &Triangles(Triangles.FArray::Add(1, sizeof(FStaticMeshTriangle)));
                    Triangle->LegacyMaterial = Section.LegacyMaterial;
                    Triangle->SmoothingMask = 0;
                    Triangle->NumUVs = 1;
                    for (INT j = 0; j < 3; j++) {
                        Triangle->Vertices[j] = LegacyVertexBuffer->Vertices(Corner[j]).Position;
                        Triangle->UVs[j][0].U = LegacyVertexBuffer->Vertices(Corner[j]).UV.U;
                        Triangle->UVs[j][0].V = LegacyVertexBuffer->Vertices(Corner[j]).UV.V;
                        Triangle->Colors[j] = FColor(255, 255, 255, 255);
                    }
                }
            } else {
                for (INT i = 0; i < Section.NumTriangles; i++) {
                    INT Corner[3];
                    Corner[0] = LegacyIndexBuffer->Indices(Section.LegacyFirstIndex + i * 3);
                    Corner[1] = LegacyIndexBuffer->Indices(Section.LegacyFirstIndex + i * 3 + 1);
                    Corner[2] = LegacyIndexBuffer->Indices(Section.LegacyFirstIndex + i * 3 + 2);

                    TArray<FStaticMeshTriangle> &Triangles = RawTriangles;
                    FStaticMeshTriangle *Triangle =
                        &Triangles(Triangles.FArray::Add(1, sizeof(FStaticMeshTriangle)));
                    Triangle->LegacyMaterial = Section.LegacyMaterial;
                    Triangle->SmoothingMask = 0;
                    Triangle->NumUVs = 1;
                    for (INT j = 0; j < 3; j++) {
                        Triangle->Vertices[j] = LegacyVertexBuffer->Vertices(Corner[j]).Position;
                        Triangle->UVs[j][0].U = LegacyVertexBuffer->Vertices(Corner[j]).UV.U;
                        Triangle->UVs[j][0].V = LegacyVertexBuffer->Vertices(Corner[j]).UV.V;
                        Triangle->Colors[j] = FColor(255, 255, 255, 255);
                    }
                }
            }
        }
    }

    LegacyVertexBuffer = 0;
    LegacyIndexBuffer = 0;
    unk_188 = 0;

    if (InternalVersion < 8) {
        if (!RawTriangles.Num())
            RawTriangles.Load();

        // Move each triangle's material into the mesh's material list.
        FStaticMeshMaterial *Material = 0;
        INT MaterialIndex = INDEX_NONE;
        for (INT i = 0; i < RawTriangles.Num(); i++) {
            FStaticMeshTriangle &Triangle = RawTriangles(i);
            if (!Material || Triangle.LegacyMaterial != Material->Material) {
                MaterialIndex = Materials.Num();
                Material = new (Materials) FStaticMeshMaterial(Triangle.LegacyMaterial);
            }
            Triangle.MaterialIndex = MaterialIndex;
            Triangle.LegacyMaterial = 0;
        }
    }
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_StaticMeshPostLoad(UStaticMesh *Mesh)
{
    Escape(&GMalloc);
    Mesh->UStaticMesh::PostLoad();
}
