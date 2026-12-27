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
#include "../core/containers.h"
#include "../core/array_empty_all_plain.h"
#include "soft_body_records.h"
#include "../render/raw_streams.h"
#include "soft_body_actors.h"
// FAKEMATCH: the original is Array.Num(). Retail's code shows the count read without a call in between.
template<class T> inline INT CountOf(const TArray<T> &Array)
{
    return Array.ArrayNum;
}


__forceinline FVector FVector::TransformPointBy(const FCoords &Coords) const
{
    FVector Temp;
    ASMTransformPoint(Coords, *this, Temp);
    return Temp;
}

struct FStreamVertex {            // 0x20 bytes
    FVector Position;             // +0x00
    FVector Normal;               // +0x0c
    FLOAT U;                      // +0x18
    FLOAT V;                      // +0x1c
};

#pragma pack(push, 4)
class FESBVertexStream : public FVertexStream {
public:
    virtual QWORD GetCacheId();
    virtual INT GetRevision();
    virtual INT GetStride();
    virtual INT GetSize();
    virtual INT HintDynamic();
    virtual INT UseNPatches();
    virtual INT GetComponents(FVertexComponent *Components);
    virtual void GetStreamData(void *Dest);
    virtual void GetRawStreamData(void **Dest, INT FirstVertex);
    TArray<FStreamVertex> Vertices; // +0x04
    QWORD CacheId;                // +0x10
    INT Revision;                 // +0x18
};
#pragma pack(pop)

class UESBRope {
public:
    virtual ~UESBRope();
    void BuildRenderData();

    BYTE unk_4[0x54 - 4];
    AESBRopeActor *Owner;                 // +0x54
    BYTE unk_58[0x70 - 0x58];
    TArray<FESBParticle> Particles;       // +0x70
    BYTE unk_7c[0x164 - 0x7c];
    FESBVertexStream VertexStream;        // +0x164
    FRawIndexBuffer IndexBuffer;          // +0x180
};

#endif
