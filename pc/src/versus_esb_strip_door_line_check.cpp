// versus_esb_strip_door_line_check.cpp -- a line against the strips of a strip door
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

    T *Data;
    INT ArrayNum;
    INT ArrayMax;
};

class AActor {
public:
    FMatrix WorldToLocal() const;                           // 0x9e3b0
    FMatrix &LocalToWorld(FMatrix &Result) const;           // 0x9e5b0
};

// The members of the patch actor, named as in the script package SoftBody.
class AESBPatchActor : public AActor {
public:
    BYTE unk_000[0x3b0];
    INT nbU;                     // +0x3b0
    INT nbV;                     // +0x3b4
};

struct FESBParticle {            // 0x48 bytes
    BYTE bFixed : 1;             // +0x00
    FVector Location;            // +0x04
    BYTE unk_10[0x48 - 0x10];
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

// The names of the members are invented from what the code does with them.
class UESBStripDoor : public UPrimitive {
public:
    virtual UBOOL LineCheck(FCheckResult &Result, AActor *Owner, const FVector &End,
                            const FVector &Start, const FVector &Extent, DWORD ExtraNodeFlags,
                            DWORD TraceFlags);

    AESBPatchActor *PatchActor;       // +0x54
    BYTE unk_058[0x70 - 0x58];
    TArray<FESBParticle> Particles;   // +0x70
    BYTE unk_07c[0x15c - 0x7c];
    INT HitParticles[4];              // +0x15c, the corners of the last quad that was hit
};

UBOOL FLineBoxIntersection(const FBox &Box, const FVector &Start, const FVector &End,
                           const FVector &Direction, const FVector &OneOverDirection); // 0x149ee0
UBOOL RayTriangleIntersect_52000(const FVector &Origin, const FVector &Dir, const FVector &A,
                                 const FVector &B, const FVector &C, const FVector &Normal,
                                 FLOAT &T, FLOAT &U, FLOAT &V);                        // 0x52000

// UESBStripDoor::LineCheck: each strip is one ring of particles, down its left side and back up its
// right side. Every quad between the two sides is tested as two triangles.
UBOOL UESBStripDoor::LineCheck(FCheckResult &Result, AActor *Owner, const FVector &End,
                               const FVector &Start, const FVector &Extent, DWORD ExtraNodeFlags,
                               DWORD TraceFlags)
{
    AESBPatchActor *Actor = PatchActor;
    FMatrix WorldToLocal = Actor->WorldToLocal();
    FMatrix LocalToWorld;
    PatchActor->LocalToWorld(LocalToWorld);

    FVector LocalStart = WorldToLocal.TransformFVector(Start);
    FVector LocalEnd = WorldToLocal.TransformFVector(End);
    FVector Direction = LocalEnd - LocalStart;
    FLOAT Length = (Direction.Size());
    FVector LineNormal = Direction.SafeNormal();
    FVector OneOverDirection(1.f / Direction.X, 1.f / Direction.Y, 1.f / Direction.Z);
    if (FLineBoxIntersection(BoundingBox, LocalStart, LocalEnd, Direction, OneOverDirection)) {
        INT nbU = Actor->nbU;
        INT nbV = Actor->nbV;
        FLOAT Time = 0.f;
        FLOAT U = 0.f;
        FLOAT V = 0.f;
        INT RingSize = nbV * 2 + 2;
        for (INT i = 0; i < nbU; i++) {
            INT First = i * RingSize;
            for (INT j = 0; j < nbV; j++) {
                INT Left = First + j;
                INT Across = nbV * 2 + 1 - j * 2;
                const FVector &A = Particles(Left).Location;
                const FVector &B = Particles(Left + 1).Location;
                const FVector &D = Particles(Left + Across - 1).Location;
                const FVector &C = Particles(Left + Across).Location;
                FVector Normal0 = ((D - A) ^ (B - A)).SafeNormal();
                FVector Normal1 = ((B - D) ^ (D - C)).SafeNormal();
                if (RayTriangleIntersect_52000(LocalStart, LineNormal, A, B, C, Normal0, Time, U,
                                               V)
                    || RayTriangleIntersect_52000(LocalStart, LineNormal, D, C, B, Normal1, Time, U,
                                                  V)) {
                    if (Time < Length) {
                        Result.Actor = PatchActor;
                        Result.Location =
                            LocalToWorld.TransformFVector(LocalStart + LineNormal * Time);
                        Result.Normal = LocalToWorld.TransformNormal(-LineNormal);
                        Result.Primitive = this;
                        Result.Time = Clamp(Time / Length, 0.f, 1.f);
                        HitParticles[0] = Left;
                        HitParticles[1] = Left + 1;
                        HitParticles[2] = Left + Across - 1;
                        HitParticles[3] = Left + Across;
                        return 0;
                    }
                }
            }
        }
    }
    return 1;
}

// Scaffolding for the link, not part of the unit.
inline void *operator new(unsigned int, void *Mem) { return Mem; }
void Escape(void *);
void Driver_LineCheck(void *Mem) { Escape(new(Mem) UESBStripDoor); }
