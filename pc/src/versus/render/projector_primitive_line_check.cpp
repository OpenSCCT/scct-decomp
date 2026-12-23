// projector_primitive_line_check.cpp -- the line test of a projector's volume (Versus)
//
// Script class members are named from the retail packages and AProjector::CalcMatrix. The names of
// the inline helpers and of the check result's members are invented from what they hold or do.
#define VERSUS_PLANE_POINT_NORMAL_CALLED   // defined below, with PlaneCheck
#define VERSUS_SCALE_VECTOR_CALLED   // defined below
#include "../build.h"
#include "../../unreal_types.h"
#include "../object/object.h"
#include "../math/core_math.h"

#define NULL 0
#define MAX_FLT (3.402823466e+38F)

extern "C" DOUBLE __cdecl sqrt(DOUBLE X);
#pragma intrinsic(sqrt)

inline FLOAT Abs(FLOAT X)
{
    *(DWORD *)&X &= 0x7fffffff;
    return X;
}

// FAKEMATCH: the originals are the scale operator and the constructor of versus/math/core_math.h, which give
// retail's bytes everywhere else. The locals only bring the products of this function into its order.
inline FVector operator*(FLOAT Scale, const FVector &V)
{
    FVector Result(V.X * Scale, V.Y * Scale, V.Z * Scale);
    return Result;
}

inline FPlane::FPlane(const FVector &InBase, const FVector &InNormal)
{
    FLOAT Dot = InBase | InNormal;
    FLOAT Distance = Dot;
    X = InNormal.X;
    Y = InNormal.Y;
    Z = InNormal.Z;
    W = Distance;
}

inline FBox::FBox(const FVector &InMin, const FVector &InMax) : Min(InMin), Max(InMax) {}

// How far a box of half size Size reaches along a plane's normal.
inline FLOAT BoxPushOut(const FVector &Normal, const FVector &Size)
{
    return Abs(Normal.X * Size.X) + Abs(Normal.Y * Size.Y) + Abs(Normal.Z * Size.Z);
}

class UClass;

class UClass : public UObject {
public:
    UClass *SuperField;
};

inline UBOOL UObject::IsA(UClass *Base) const
{
    for (UClass *TempClass = Class; TempClass; TempClass = TempClass->SuperField) {
        if (TempClass == Base)
            return 1;
    }
    return 0;
}

template <class T> inline T *Cast(UObject *Object)
{
    return Object && Object->IsA(&T::PrivateStaticClass) ? (T *)Object : NULL;
}

class AActor : public UObject {
public:
    BYTE unk_28[0x2f8 - 0x28];
};

class AProjector : public AActor {
public:
    static UClass PrivateStaticClass;

    FPlane FrustumPlanes[6];    // 0x2f8
    FVector FrustumVertices[8]; // 0x358
    BYTE unk_3b8[0x444 - 0x3b8];
    FBox Box;                   // 0x444
};

class UPrimitive;

struct FCheckResult {
    FCheckResult *Next;
    AActor *Actor;
    FVector Location;
    FVector Normal;
    UPrimitive *Primitive;
    FLOAT Time;
};

class UPrimitive : public UObject {
public:
    virtual void VirtualSlot22();
    virtual UBOOL LineCheck(
        FCheckResult &Result,
        AActor *Owner,
        const FVector &End,
        const FVector &Start,
        const FVector &Extent,
        DWORD ExtraNodeFlags,
        DWORD TraceFlags);
};

class UProjectorPrimitive : public UPrimitive {
public:
    virtual UBOOL LineCheck(
        FCheckResult &Result,
        AActor *Owner,
        const FVector &End,
        const FVector &Start,
        const FVector &Extent,
        DWORD ExtraNodeFlags,
        DWORD TraceFlags);
};

// UProjectorPrimitive::LineCheck: clips the line against the projector's frustum and its bounding
// box, both grown by Extent. Returns 0 and fills Result on a hit, 1 on a miss.
UBOOL UProjectorPrimitive::LineCheck(
    FCheckResult &Result,
    AActor *Owner,
    const FVector &End,
    const FVector &Start,
    const FVector &Extent,
    DWORD ExtraNodeFlags,
    DWORD TraceFlags)
{
    if (!Owner)
        return 1;
    AProjector *Projector = Cast<AProjector>(Owner);

    FVector Min = Projector->Box.Min - Extent;
    FVector Max = Projector->Box.Max + Extent;
    FBox Box(Min, Max);
    FVector Normals[6];
    INT i = 0;
    do {
        Normals[i] = FVector(Projector->FrustumPlanes[i]);
        i++;
    } while (i < 6);

    // The normals of all these planes point into the volume.
    FPlane Planes[12];
    FPlane *NextPlane = Planes;
    *NextPlane++ = FPlane(
        Projector->FrustumVertices[0] - BoxPushOut(Normals[0], Extent) * Normals[0], Normals[0]);
    *NextPlane++ = FPlane(
        Projector->FrustumVertices[0] - BoxPushOut(Normals[1], Extent) * Normals[1], Normals[1]);
    *NextPlane++ = FPlane(
        Projector->FrustumVertices[1] - BoxPushOut(Normals[2], Extent) * Normals[2], Normals[2]);
    *NextPlane++ = FPlane(
        Projector->FrustumVertices[2] - BoxPushOut(Normals[3], Extent) * Normals[3], Normals[3]);
    *NextPlane++ = FPlane(
        Projector->FrustumVertices[3] - BoxPushOut(Normals[4], Extent) * Normals[4], Normals[4]);
    *NextPlane++ = FPlane(
        Projector->FrustumVertices[4] - BoxPushOut(Normals[5], Extent) * Normals[5], Normals[5]);
    *NextPlane++ = FPlane(0.f, 0.f, 1.f, Box.Min.Z);
    *NextPlane++ = FPlane(0.f, 0.f, -1.f, -Box.Max.Z);
    *NextPlane++ = FPlane(1.f, 0.f, 0.f, Box.Min.X);
    *NextPlane++ = FPlane(-1.f, 0.f, 0.f, -Box.Max.X);
    *NextPlane++ = FPlane(0.f, 1.f, 0.f, Box.Min.Y);
    *NextPlane++ = FPlane(0.f, -1.f, 0.f, -Box.Max.Y);

    FVector Delta = End - Start;
    INT HitPlane = -1;
    FVector Dir = Delta.SafeNormal();
    FLOAT Size = Delta.Size();
    FLOAT MinTime = -MAX_FLT;
    FLOAT MaxTime = Size;

    for (INT j = 0; j < 12; j++) {
        FPlane Plane = Planes[j].Flip();
        FLOAT Dot = Dir | Plane;
        FLOAT Dist = Plane.PlaneDot(Start);
        if (Dot == 0.f) {
            if (Dist > 0.f)
                return 1;
        } else {
            FLOAT Time = -(Dist / Dot);
            if (Dot < 0.f) {
                if (Time > MaxTime)
                    return 1;
                if (Time > MinTime) {
                    MinTime = Time;
                    HitPlane = j;
                }
            } else {
                if (Time < 0.f)
                    return 1;
                if (Time < MaxTime)
                    MaxTime = Time;
            }
        }
    }

    // A line that starts inside is reported at its start, whether or not it leaves the volume.
    if (MinTime >= 0.f) {
        Result.Time = MinTime / Size;
        Result.Location = Start + Delta * Result.Time;
        Result.Actor = Owner;
        Result.Primitive = NULL;
        Result.Normal = (const FVector &)Planes[HitPlane] * -1.f;
    } else if (MaxTime < Size) {
        Result.Time = 0.f;
        Result.Location = Start;
        Result.Actor = Owner;
        Result.Primitive = NULL;
        Result.Normal = Dir * -1.f;
    } else {
        Result.Time = 0.f;
        Result.Location = Start;
        Result.Actor = Owner;
        Result.Primitive = NULL;
        Result.Normal = Dir * -1.f;
    }
    return 0;
}

// Scaffolding for the link, not part of the unit.
inline void *operator new(unsigned int, void *Mem) { return Mem; }
void Escape(void *);
void Driver_ProjectorLineCheck(void *Mem) { Escape(new (Mem) UProjectorPrimitive); }
