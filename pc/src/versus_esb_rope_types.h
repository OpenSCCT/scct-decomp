// versus_esb_rope_types.h -- the soft body rope: its particles, its actor and its render data
//
// Members of the actor carry the names of the script class ESBRopeActor. The others are named
// after what the code does with them.
#ifndef VERSUS_ESB_ROPE_TYPES_H
#define VERSUS_ESB_ROPE_TYPES_H

#include "versus_build.h"
#include "unreal_types.h"

typedef unsigned short _WORD;

extern "C" double __cdecl sqrt(double);
#pragma intrinsic(sqrt)
inline FLOAT appSqrt(FLOAT Value) { return (FLOAT)sqrt(Value); }
template<class T> inline T Abs(const T &A) { return A >= (T)0 ? A : -A; }

#define SMALL_NUMBER (1.e-8f)
#define PI (3.1415926535897932f)

struct FCoords;
struct FVector;

extern const FVector &GMath_Zero;
extern const FVector &GMath_UnitX;
extern const FVector &GMath_UnitZ;

struct FVector {
    FLOAT X, Y, Z;

    FVector() {}
    FVector(const FVector &V) : X(V.X), Y(V.Y), Z(V.Z) {}
    FVector(FLOAT InX, FLOAT InY, FLOAT InZ) : X(InX), Y(InY), Z(InZ) {}
    FVector operator^(const FVector &V) const
    {
        return FVector(Y * V.Z - Z * V.Y, Z * V.X - X * V.Z, X * V.Y - Y * V.X);
    }
    FVector operator+(const FVector &V) const { return FVector(X + V.X, Y + V.Y, Z + V.Z); }
    FVector operator-(const FVector &V) const { return FVector(X - V.X, Y - V.Y, Z - V.Z); }
    FVector operator*(FLOAT Scale) const { return FVector(X * Scale, Y * Scale, Z * Scale); }
    FVector operator-() const { return FVector(-X, -Y, -Z); }
    FLOAT Size() const { return appSqrt(X * X + Y * Y + Z * Z); }
    FLOAT SizeSquared() const { return X * X + Y * Y + Z * Z; }
    FVector SafeNormal() const
    {
        FLOAT SquareSum = SizeSquared();
        if (SquareSum < SMALL_NUMBER)
            return GMath_Zero;
        FLOAT Scale = 1.0f / appSqrt(SquareSum);
        return FVector(X * Scale, Y * Scale, Z * Scale);
    }
    FVector TransformPointBy(const FCoords &Coords) const;
};

struct FCoords {
    FVector Origin;
    FVector XAxis;
    FVector YAxis;
    FVector ZAxis;

    FCoords() {}
    FCoords(const FVector &InOrigin, const FVector &InX, const FVector &InY, const FVector &InZ)
        : Origin(InOrigin), XAxis(InX), YAxis(InY), ZAxis(InZ) {}
    FCoords &operator*=(const FCoords &TransformCoords);        // 0x40ca0
    FCoords Transpose() const;                                  // 0x92c40
    FCoords &RotateAboutAxis(FLOAT Angle, const FVector &Axis); // 0x50920
};

// Retail holds this hand-written x87 block on its own at 0x40a30 and also expanded in callers,
// where it loads its three pointers from stack slots.
__forceinline void ASMTransformPoint(const FCoords &Coords, const FVector &InVector,
                                     FVector &OutVector)
{
    __asm {
        mov esi, InVector
        mov edx, Coords
        mov edi, OutVector
        fld dword ptr [esi]
        fld dword ptr [esi + 4]
        fld dword ptr [esi + 8]
        fxch st(2)
        fsub dword ptr [edx]
        fxch
        fsub dword ptr [edx + 4]
        fxch st(2)
        fsub dword ptr [edx + 8]
        fxch
        fld st(0)
        fmul dword ptr [edx + 12]
        fld st(1)
        fmul dword ptr [edx + 24]
        fxch st(2)
        fmul dword ptr [edx + 36]
        fxch st(4)
        fld st(0)
        fmul dword ptr [edx + 16]
        fld st(1)
        fmul dword ptr [edx + 28]
        fxch st(2)
        fmul dword ptr [edx + 40]
        fxch
        faddp st(3), st(0)
        faddp st(5), st(0)
        faddp st(2), st(0)
        fxch st(2)
        fld st(0)
        fmul dword ptr [edx + 20]
        fld st(1)
        fmul dword ptr [edx + 32]
        fxch st(2)
        fmul dword ptr [edx + 44]
        fxch
        faddp st(4), st(0)
        faddp st(4), st(0)
        faddp st(1), st(0)
        fxch
        fstp dword ptr [edi]
        fstp dword ptr [edi + 4]
        fstp dword ptr [edi + 8]
    }
}

__forceinline FVector FVector::TransformPointBy(const FCoords &Coords) const
{
    FVector Temp;
    ASMTransformPoint(Coords, *this, Temp);
    return Temp;
}

class FMalloc {
public:
    virtual void *Malloc(DWORD Count, const TCHAR *Tag) = 0;
    virtual void *Realloc(void *Original, DWORD Count, const TCHAR *Tag) = 0;
    virtual void Free(void *Original) = 0;
};
extern FMalloc *GMalloc;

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
