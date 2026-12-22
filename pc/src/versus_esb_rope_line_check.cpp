// versus_esb_rope_line_check.cpp -- a line against the links of a soft body rope
#include "versus_engine_math.h"

struct FMatrix {
    FLOAT M[4][4];

    FMatrix() {}
    FPlane TransformFPlane(const FPlane &Plane) const;      // 0x4fe60
    FVector TransformFVector(const FVector &Point) const
    {
        return TransformFPlane(FPlane(Point.X, Point.Y, Point.Z, 1.f));
    }
    FPlane TransformNormal(const FVector &Normal) const
    {
        return TransformFPlane(FPlane(Normal.X, Normal.Y, Normal.Z, 0.f));
    }
};

struct FBox {
    FVector Min;
    FVector Max;
};

template<class T> class TArray {
public:
    T &operator()(INT Index) { return Data[Index]; }
    INT Num() const { return ArrayNum; }

    T *Data;
    INT ArrayNum;
    INT ArrayMax;
};

class AActor {
public:
    FMatrix WorldToLocal() const;                           // 0x9e3b0
    FMatrix &LocalToWorld(FMatrix &Result) const;           // 0x9e5b0

    BYTE unk_000[0x268];
    FLOAT CollisionRadius;       // +0x268
};

struct FESBParticle {            // 0x48 bytes
    BYTE bFixed : 1;             // +0x00
    FVector Location;            // +0x04
    BYTE unk_10[0x48 - 0x10];
};

// Two particles held at a distance. The names are invented, as in versus_soft_body_links.cpp.
struct FESBLink {
    INT A;
    INT B;
    FLOAT Length;
};

class UPrimitive;

struct FCheckResult {
    FCheckResult *Next;
    AActor *Actor;               // +0x04
    FVector Location;            // +0x08
    FVector Normal;              // +0x14
    UPrimitive *Primitive;       // +0x20
    FLOAT Time;                  // +0x24
};

class UPrimitive {
public:
    virtual UBOOL LineCheck(FCheckResult &Result, AActor *Owner, const FVector &End,
                            const FVector &Start, const FVector &Extent, DWORD ExtraNodeFlags,
                            DWORD TraceFlags);

    BYTE unk_04[0x28 - 0x04];
    FBox BoundingBox;            // +0x28
    BYTE unk_40[0x54 - 0x40];
};

class UESBRope : public UPrimitive {
public:
    virtual UBOOL LineCheck(FCheckResult &Result, AActor *Owner, const FVector &End,
                            const FVector &Start, const FVector &Extent, DWORD ExtraNodeFlags,
                            DWORD TraceFlags);

    AActor *RopeActor;                // +0x54
    BYTE unk_058[0x70 - 0x58];
    TArray<FESBParticle> Particles;   // +0x70
    TArray<FESBLink> Links;           // +0x7c
    BYTE unk_088[0x15c - 0x88];
    INT HitParticles[2];              // +0x15c, the ends of the last link that was hit
};

UBOOL FLineBoxIntersection(const FBox &Box, const FVector &Start, const FVector &End,
                           const FVector &Direction, const FVector &OneOverDirection); // 0x149ee0
FLOAT SegmentSegmentDist(const FVector &P0, const FVector &P1, const FVector &Q0,
                         const FVector &Q1);                                           // 0x524f0

// UESBRope::LineCheck: the line hits a link that it passes closer than the radius of the actor.
UBOOL UESBRope::LineCheck(FCheckResult &Result, AActor *Owner, const FVector &End,
                          const FVector &Start, const FVector &Extent, DWORD ExtraNodeFlags,
                          DWORD TraceFlags)
{
    FMatrix WorldToLocal = RopeActor->WorldToLocal();
    FMatrix LocalToWorld;
    RopeActor->LocalToWorld(LocalToWorld);

    FVector LocalStart = WorldToLocal.TransformFVector(Start);
    FVector LocalEnd = WorldToLocal.TransformFVector(End);
    FVector Direction = LocalEnd - LocalStart;
    FVector OneOverDirection(1.f / Direction.X, 1.f / Direction.Y, 1.f / Direction.Z);
    FLOAT Radius = RopeActor->CollisionRadius + Extent.X;
    if (FLineBoxIntersection(BoundingBox, LocalStart, LocalEnd, Direction, OneOverDirection)) {
        for (INT i = 0; i < Links.Num(); i++) {
            const FESBLink &Link = Links(i);
            if (SegmentSegmentDist(LocalStart, LocalEnd, Particles(Link.A).Location,
                                   Particles(Link.B).Location) < Radius) {
                Result.Actor = RopeActor;
                FVector Middle = (Particles(Link.A).Location
                                  + Particles(Link.B).Location) * 0.5f;
                Result.Location = LocalToWorld.TransformFVector(Middle);
                Result.Normal = LocalToWorld.TransformNormal(-Direction.SafeNormal());
                Result.Primitive = this;
                Result.Time = Clamp((Middle - LocalStart).Size() / Direction.Size(), 0.f, 1.f);
                HitParticles[0] = Link.A;
                HitParticles[1] = Link.B;
                return 0;
            }
        }
    }
    return 1;
}

// Scaffolding for the link, not part of the unit.
inline void *operator new(unsigned int, void *Mem) { return Mem; }
void Escape(void *);
void Driver_LineCheck(void *Mem) { Escape(new(Mem) UESBRope); }
