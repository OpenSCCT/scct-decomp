// versus_model_render_sections.h -- the model classes that take part in building render sections
//
// Class and member names other than UModel's say what this code uses them for; they are inferred,
// not read from the executable. Members this code does not touch are named by offset.
#ifndef VERSUS_MODEL_RENDER_SECTIONS_H
#define VERSUS_MODEL_RENDER_SECTIONS_H

typedef unsigned char BYTE;
typedef unsigned short WORD;
typedef unsigned short TCHAR;
typedef short SWORD;
typedef int INT;
typedef unsigned long DWORD;
typedef DWORD UBOOL;
typedef float FLOAT;
typedef double DOUBLE;
typedef unsigned __int64 QWORD;

enum { INDEX_NONE = -1 };

extern "C" __declspec(dllimport) double __cdecl floor(double);
inline INT appFloor(FLOAT Value) { return (INT)floor(Value); }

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
    INT Num() const { return ArrayNum; }
    INT Add(INT Count, INT ElementSize)
    {
        INT Index = ArrayNum;
        if ((ArrayNum += Count) > ArrayMax) {
            ArrayMax = ArrayNum + 3 * ArrayNum / 8 + 32;
            if (Data == 0)
                Data = GMalloc->Malloc(ArrayMax * ElementSize, L"FArray::Add");
            else
                Data = GMalloc->Realloc(Data, ArrayMax * ElementSize, L"FArray");
        }
        return Index;
    }

    void *Data;
    INT ArrayNum;
    INT ArrayMax;
};

template <class T> class TArray : public FArray {
public:
    TArray() {}
    ~TArray();
    T &operator()(INT i) { return ((T *)Data)[i]; }
    const T &operator()(INT i) const { return ((const T *)Data)[i]; }
    INT Add(INT Count = 1) { return FArray::Add(Count, sizeof(T)); }
    void Empty()
    {
        for (INT i = 0; i < ArrayNum; i++)
            (&(*this)(i))->~T();
        ArrayNum = 0;
        if (Data) {
            GMalloc->Free(Data);
            Data = 0;
            ArrayMax = 0;
        }
    }
};

// Constructs an element at the end of an array.
template <class T> inline void *operator new(unsigned int Size, TArray<T> &Array)
{
    INT Index = Array.Add(1);
    return &Array(Index);
}

class UObject {
public:
    virtual ~UObject();
    BYTE unk_4[0x28 - 0x4];
};

// An array that also records the object it belongs to.
template <class T> class TTransArray : public TArray<T> {
public:
    UObject *Owner;
};

struct FVector {
    FLOAT X, Y, Z;

    FVector() {}
    FVector(FLOAT InX, FLOAT InY, FLOAT InZ) : X(InX), Y(InY), Z(InZ) {}
    FVector(const FVector &V) : X(V.X), Y(V.Y), Z(V.Z) {}
};

struct FPlane : public FVector {
    FLOAT W;

    FPlane() {}
    FPlane(const FVector &V, FLOAT InW) : FVector(V.X, V.Y, V.Z), W(InW) {}
};

struct FMatrix {
    FLOAT M[4][4];

    FMatrix() {}
    FPlane TransformFPlane(const FPlane &P) const;
};

struct FCoords {
    FVector Origin;
    FVector XAxis;
    FVector YAxis;
    FVector ZAxis;

    FCoords() {}
    FCoords(const FVector &InOrigin, const FVector &InX, const FVector &InY, const FVector &InZ)
        : Origin(InOrigin), XAxis(InX), YAxis(InY), ZAxis(InZ) {}
    FMatrix Matrix() const;
};

// Facts about the machine.
struct FPlatformInfo {
    BYTE unk_0[0x78];
    INT unk_78;
};
extern FPlatformInfo *GPlatformInfo;

class UMaterial : public UObject {
public:
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual INT MaterialUSize();
    virtual INT MaterialVSize();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual UBOOL Slot32();
};

class UEngine : public UObject {
public:
    BYTE unk_28[0x40 - 0x28];
    UMaterial *DefaultMaterial;
};
extern UEngine *GEngine;

class URenderDevice : public UObject {
public:
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void FlushResource(QWORD CacheId);
};

struct FBspNode {
    FPlane Plane;
    BYTE unk_10[0x28 - 0x10];
    INT iVertPool;
    INT iSurf;
    BYTE unk_30[0x3c - 0x30];
    INT iLightMap;
    BYTE unk_40[0x50 - 0x40];
    SWORD iSection;
    SWORD iFirstVertex;
    BYTE unk_54[0x5a - 0x54];
    BYTE NumVertices;
    BYTE NodeFlags;
};

struct FBspSurf {
    BYTE unk_0[0x10];
    UMaterial *Material;
    DWORD PolyFlags;
    WORD pBase;
    WORD vNormal;
    WORD vTextureU;
    WORD vTextureV;
    BYTE unk_20[0x2c - 0x20];
};

struct FVert {
    SWORD pVertex;
};

struct FLightMap {
    BYTE unk_0[0x8];
    INT iTexture;
    BYTE unk_c[0x4];
    INT unk_10;
    INT OffsetX;
    INT OffsetY;
    BYTE unk_1c[0x28 - 0x1c];
    FMatrix WorldToLightMap;
    BYTE unk_68[0xa4 - 0x68];
};

// guess: the edge of the texture that light maps are packed into.
#define LIGHTMAP_TEXTURE_SIZE 512

struct FBspVertex {
    FVector Position;
    FVector Normal;
    FLOAT U, V;
    FLOAT U2, V2;
};

extern QWORD GCacheIdCounter;

#pragma pack(push, 4)
// The vertices of the nodes that are drawn together.
class FBspVertexStream {
public:
    FBspVertexStream();
    virtual INT GetComponents(struct FVertexComponent *Components);

    TArray<FBspVertex> Vertices;
    QWORD CacheId;
    INT Revision;
};

// An array without a capacity field.
class FByteArray {
public:
    FByteArray() : Data(0), ArrayNum(0) {}
    ~FByteArray();

    void *Data;
    INT ArrayNum;
};

class __declspec(novtable) FBspSection : public FBspVertexStream {
public:
    FBspSection(UMaterial *InMaterial, DWORD InPolyFlags, INT InLightMapTexture, INT In2c);
    ~FBspSection();

    INT NumNodes;
    UMaterial *Material;
    DWORD PolyFlags;
    INT iLightMapTexture;
    INT unk_2c;
    FByteArray unk_30;
};
#pragma pack(pop)

class UPrimitive : public UObject {
public:
    BYTE unk_28[0x50 - 0x28];
};

class UModel : public UPrimitive {
public:
    void ClearRenderData(URenderDevice *RenDev);
    void BuildRenderData();

    UObject *Polys;
    TTransArray<FBspNode> Nodes;
    TTransArray<FVert> Verts;
    TTransArray<FVector> Vectors;
    TTransArray<FVector> Points;
    TTransArray<FBspSurf> Surfs;
    BYTE unk_a4[0xd4 - 0xa4];
    TArray<FBspSection> Sections;
    BYTE unk_e0[0xec - 0xe0];
    TArray<FLightMap> LightMaps;
};

#endif
