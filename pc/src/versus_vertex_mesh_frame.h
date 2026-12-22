// versus_vertex_mesh_frame.h -- what computing a vertex mesh's current frame touches
//
// The classes and the animation members follow versus_vertex_mesh_instance.h; the names of the
// Cached members and TweenProgress describe their use and are invented. Members named unk_<offset>
// cover ranges this code does not touch.
#ifndef VERSUS_VERTEX_MESH_FRAME_H
#define VERSUS_VERTEX_MESH_FRAME_H

#include "versus_build.h"
#include "unreal_types.h"

extern "C" __declspec(dllimport) double __cdecl floor(double);

template <class T> inline T Min(const T A, const T B) { return (A <= B) ? A : B; }
template <class T> inline T Max(const T A, const T B) { return (A >= B) ? A : B; }
inline INT appFloor(FLOAT Value) { return (INT)floor(Value); }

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
    INT Num() const { return ArrayNum; }
    INT Add(INT Count, INT ElementSize);                    // 0x44e0

    void *Data;
    INT ArrayNum;
    INT ArrayMax;
};

template <class T> class TArray : public FArray {
public:
    T &operator()(INT i) { return ((T *)Data)[i]; }
    const T &operator()(INT i) const { return ((const T *)Data)[i]; }
    INT Add(INT Count = 1) { return FArray::Add(Count, sizeof(T)); }
    void Empty()
    {
        ArrayNum = 0;
        if (Data) {
            GMalloc->Free(Data);
            Data = 0;
            ArrayMax = 0;
        }
    }
};

enum EName { NAME_None };

class FName {
public:
    INT Index;

    FName() {}
    FName(EName N) : Index(N) {}
    UBOOL operator==(const FName &Other) const { return Index == Other.Index; }
    UBOOL operator!=(const FName &Other) const { return Index != Other.Index; }
};

struct FVector {
    FLOAT X, Y, Z;

    FVector() {}
    FVector(FLOAT InX, FLOAT InY, FLOAT InZ) : X(InX), Y(InY), Z(InZ) {}
    FVector operator+(const FVector &V) const { return FVector(X + V.X, Y + V.Y, Z + V.Z); }
    FVector operator-(const FVector &V) const { return FVector(X - V.X, Y - V.Y, Z - V.Z); }
    FVector operator*(FLOAT Scale) const { return FVector(X * Scale, Y * Scale, Z * Scale); }
    FVector &operator+=(const FVector &V) { X += V.X; Y += V.Y; Z += V.Z; return *this; }
};

// A vertex packed into four bytes.
struct FMeshVert {
    INT X : 11;
    INT Y : 11;
    INT Z : 10;

    FVector Vector() const { return FVector(X, Y, Z); }
};

// A vertex normal packed into four bytes, each component offset by 512.
struct FMeshNorm {
    DWORD X : 10;
    DWORD Y : 10;
    DWORD Z : 10;
};

// One corner of a triangle.
struct FMeshWedge {
    _WORD VertexIndex;
    FLOAT U;
    FLOAT V;
};

// One vertex of a vertex stream.
struct FStreamVertex {
    FVector Position;
    FVector Normal;
    FLOAT U;
    FLOAT V;
};

struct FMeshAnimSeq {
    FName Name;
    BYTE unk_4[0x10 - 0x4];
    INT StartFrame;
    INT NumFrames;
};

class AActor;
class FLevelSceneNode;

class UObject {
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

    BYTE unk_28[0x50 - 0x28];
};

class UMesh : public UPrimitive {
public:
    class UMeshInstance *DefaultInstance;                   // +0x50
};

class ULodMesh : public UMesh {
public:
    INT unk_54;
    INT VertexCount;                                        // +0x58
    TArray<FMeshVert> Verts;                                // +0x5c
    BYTE unk_68[0xbc - 0x68];
    TArray<FMeshWedge> Wedges;                              // +0xbc
    BYTE unk_c8[0xf4 - 0xc8];
};

class UVertMesh : public ULodMesh {
public:
    BYTE unk_f4[0x100 - 0xf4];
    TArray<FMeshNorm> Normals;                              // +0x100
};

class UMeshInstance : public UPrimitive {
public:
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual UMesh *GetMesh();                               // slot 32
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
    virtual void VirtualSlot65();
    virtual void GetFrame(AActor *Owner, FLevelSceneNode *SceneNode, FVector *ResultVerts,
                          INT Stride, INT &VertexCount, INT Task); // slot 66
};

class UVertMeshInstance : public UMeshInstance {
public:
    virtual void GetFrame(AActor *Owner, FLevelSceneNode *SceneNode, FVector *ResultVerts,
                          INT Stride, INT &VertexCount, INT Task);
    FMeshAnimSeq *FindAnimSeq(FName Name);                  // 0x81d00

    BYTE unk_50[0x78 - 0x50];
    TArray<FVector> CachedVerts;                            // +0x78
    TArray<FVector> CachedNormals;                          // +0x84
    FLOAT CachedFrame;                                      // +0x90
    FName CachedSequence;                                   // +0x94
    INT CachedVertexCount;                                  // +0x98
    UMesh *CachedMesh;                                      // +0x9c
    FLOAT TweenProgress;                                    // +0xa0
    BYTE unk_a4[0xb0 - 0xa4];
    FName AnimSequence;                                     // +0xb0
    FLOAT AnimRate;                                         // +0xb4
    FLOAT AnimFrame;                                        // +0xb8
};
#pragma pack(pop)

typedef char UVertMesh_size[sizeof(UVertMesh) == 0x10c ? 1 : -1];
typedef char UVertMeshInstance_frame[sizeof(UVertMeshInstance) == 0xbc ? 1 : -1];

#endif
