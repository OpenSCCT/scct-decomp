// esb_rope_types.h -- the soft body rope: its particles, its actor and its render data
//
// Members of the actor carry the names of the script class ESBRopeActor. The others are named
// after what the code does with them.
#ifndef VERSUS_SOFTBODY_ESB_ROPE_TYPES_H
#define VERSUS_SOFTBODY_ESB_ROPE_TYPES_H

#include "../build.h"
#include "../../unreal_types.h"
#include "../core/memory_allocator.h"
#include "../math/core_math.h"

extern "C" double __cdecl sqrt(double);
#pragma intrinsic(sqrt)
template<class T> inline T Abs(const T &A) { return A >= (T)0 ? A : -A; }

#define SMALL_NUMBER (1.e-8f)
#define PI (3.1415926535897932f)

inline FVector FVector::SafeNormal() const
{
    FLOAT SquareSum = SizeSquared();
    if (SquareSum < SMALL_NUMBER)
        return GMath_Zero;
    FLOAT Scale = 1.0f / appSqrt(SquareSum);
    return FVector(X * Scale, Y * Scale, Z * Scale);
}

#include "../math/asm_transform_point.h"

__forceinline FVector FVector::TransformPointBy(const FCoords &Coords) const
{
    FVector Temp;
    ASMTransformPoint(Coords, *this, Temp);
    return Temp;
}

class FArray {
public:
    INT Add(INT Count, INT ElementSize);                        // 0x44e0

    void *Data;
    INT ArrayNum;
    INT ArrayMax;
};

template<class T> class TArray : public FArray {
public:
    T &operator()(INT Index) { return ((T *)Data)[Index]; }
    INT Num() const { return ArrayNum; }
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

struct FESBParticle {             // 0x48 bytes
    DWORD bFixed : 1;             // +0x00
    FVector Location;             // +0x04
    FVector OldLocation;          // +0x10
    FVector Acceleration;         // +0x1c
    FVector WindForce;            // +0x28
    FVector Force;                // +0x34
    FLOAT U;                      // +0x40
    FLOAT V;                      // +0x44
};

struct FStreamVertex {            // 0x20 bytes
    FVector Position;             // +0x00
    FVector Normal;               // +0x0c
    FLOAT U;                      // +0x18
    FLOAT V;                      // +0x1c
};

class FRenderResource {
public:
    virtual ~FRenderResource();
};

class FRopeVertexStream : public FRenderResource {
public:
    TArray<FStreamVertex> Vertices; // +0x04
    DWORD CacheId[2];             // +0x10
    INT Revision;                 // +0x18
};

class FRawIndexBuffer : public FRenderResource {
public:
    TArray<_WORD> Indices;        // +0x04
    DWORD CacheId[2];             // +0x10
    INT Revision;                 // +0x18
};

class AESBRopeActor {
public:
    BYTE unk_0[0x268];
    FLOAT CollisionRadius;        // +0x268
    FLOAT CollisionHeight;        // +0x26c
    BYTE unk_270[0x394 - 0x270];
    FLOAT scaleU;                 // +0x394
    FLOAT lengthV;                // +0x398
    INT nbSeg;                    // +0x39c
    FLOAT Length;                 // +0x3a0
    FLOAT Radius;                 // +0x3a4
};

class UESBRope {
public:
    virtual ~UESBRope();
    void BuildRenderData();

    BYTE unk_4[0x54 - 4];
    AESBRopeActor *Owner;                 // +0x54
    BYTE unk_58[0x70 - 0x58];
    TArray<FESBParticle> Particles;       // +0x70
    BYTE unk_7c[0x164 - 0x7c];
    FRopeVertexStream VertexStream;       // +0x164
    FRawIndexBuffer IndexBuffer;          // +0x180
};

#endif
