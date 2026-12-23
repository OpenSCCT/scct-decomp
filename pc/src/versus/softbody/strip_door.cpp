// strip_door.cpp -- the strip door builds its vertices from its particles
#include "../math/engine_math.h"
#include "../core/memory_allocator.h"
#include "../core/containers.h"
#include "../core/array_empty_all_plain.h"
#include "../math/core_math.h"

// FAKEMATCH: the original is operator^ of versus/math/core_math.h, a free function. As a member it gives
// retail's order of the x87 loads in this function. The type and its method are invented for that.
struct FCrossVector : public FVector {
    FVector Cross(const FVector &V) const
    {
        return FVector(Y * V.Z - Z * V.Y, Z * V.X - X * V.Z, X * V.Y - Y * V.X);
    }
};

// FAKEMATCH: the original indexes the arrays themselves. The bytes need one more inline call between
// the source and the element here.
template<class T> inline T &ItemAt(TArray<T> &Array, INT Index) { return Array(Index); }

// FVector::SafeNormal: the unit vector, or zero for a vector too short to have a direction.
inline FVector FVector::SafeNormal() const
{
    FLOAT SquareSum = X * X + Y * Y + Z * Z;
    if (SquareSum < 1.e-8f)
        return GMath_Zero;
    FLOAT Scale = 1.f / (FLOAT)sqrt(SquareSum);
    return FVector(X * Scale, Y * Scale, Z * Scale);
}

// A particle of the soft body. The two accessors are inferred from the generated code; their names
// are invented.
struct FESBParticle {            // 0x48 bytes
    BYTE bFixed : 1;             // +0x00
    FVector Location;            // +0x04
    FVector OldLocation;         // +0x10
    FVector Acceleration;        // +0x1c
    FVector ConstantForce;       // +0x28
    FVector Force;               // +0x34
    FLOAT U;                     // +0x40
    FLOAT V;                     // +0x44

    FLOAT GetV() const { return V; }
    const FVector &GetLocation() const { return Location; }
};

struct FESBVertex {              // 0x20 bytes
    FVector Position;
    FVector Normal;
    FLOAT U;
    FLOAT V;
};

// The members of the patch actor, named as in the script package SoftBody.
class AESBPatchActor {
public:
    BYTE unk_000[0x268];
    FLOAT CollisionRadius;       // +0x268
    FLOAT CollisionHeight;       // +0x26c
    BYTE unk_270[0x398 - 0x270];
    FLOAT scaleU;                // +0x398
    FLOAT scaleV;                // +0x39c
    FLOAT ULength;               // +0x3a0
    FLOAT VLength;               // +0x3a4
    FLOAT prevUlength;           // +0x3a8
    FLOAT prevVlength;           // +0x3ac
    INT nbU;                     // +0x3b0
    INT nbV;                     // +0x3b4
};

class UESBStripDoor {
public:
    virtual void BuildMesh();
    FESBParticle &GetParticle(INT Index) { return ItemAt(Particles, Index); }    // invented name

    BYTE unk_004[0x54 - 4];
    AESBPatchActor *Owner;            // +0x54
    BYTE unk_058[0x70 - 0x58];
    TArray<FESBParticle> Particles;   // +0x70
    BYTE unk_07c[0x170 - 0x7c];
    TArray<FESBVertex> Vertices;      // +0x170
    BYTE unk_17c[0x184 - 0x17c];
    INT VertexRevision;               // +0x184
    BYTE unk_188[0x18c - 0x188];
    TArray<_WORD> Indices;            // +0x18c
    BYTE unk_198[0x1a0 - 0x198];
    INT IndexRevision;                // +0x1a0
};

// UESBStripDoor::BuildMesh: each strip is one ring of particles, down its left side and back up its
// right side.
void UESBStripDoor::BuildMesh()
{
    INT nbU = Owner->nbU;
    INT nbV = Owner->nbV;
    FLOAT scaleU = Owner->scaleU;
    FLOAT scaleV = Owner->scaleV;
    INT RingSize = nbV * 2 + 2;
    INT j;
    INT NumVertices = nbU * RingSize;

    if (Indices.Num() == 0) {
        Indices.Add(nbU * nbV * 6);
        INT n = 0;
        for (INT i = 0; i < nbU; i++) {
            INT First = i * RingSize;
            for (j = 0; j < nbV; j++) {
                INT Left = First + j;
                INT Across = nbV * 2 + 1 - j * 2;
                ItemAt(Indices, n++) = Left;
                ItemAt(Indices, n++) = Left + 1;
                ItemAt(Indices, n++) = Left + Across;
                ItemAt(Indices, n++) = Left + Across;
                ItemAt(Indices, n++) = Left + 1;
                ItemAt(Indices, n++) = Left + Across - 1;
            }
        }
        IndexRevision++;
    }

    Vertices.Empty();
    Vertices.Add(NumVertices);

    for (INT i = 0; i < nbU; i++) {
        FLOAT StepU = 1.f / nbU;
        FLOAT LeftU = i * StepU;
        FLOAT RightU = LeftU + StepU;
        // The two corners at the start of the strip.
        {
            INT Index = i * RingSize;
            FESBVertex &Vertex = ItemAt(Vertices, Index);
            FESBParticle &Particle = GetParticle(Index);
            FVector ToPrev =
                GetParticle(Index + RingSize - 1).GetLocation() - Particle.GetLocation();
            FVector ToNext = GetParticle(Index + 1).GetLocation() - Particle.GetLocation();
            Vertex.Position = Particle.GetLocation();
            FVector Normal = ((const FCrossVector &)ToPrev).Cross(ToNext);
            Vertex.Normal = Normal.SafeNormal();
            Vertex.U = LeftU * scaleU;
            Vertex.V = Particle.GetV() * scaleV;
        }
        {
            INT Index = i * RingSize + RingSize - 1;
            FESBVertex &Vertex = ItemAt(Vertices, Index);
            FESBParticle &Particle = GetParticle(Index);
            FVector ToPrev = GetParticle(Index - 1).GetLocation() - Particle.GetLocation();
            FVector ToNext =
                GetParticle(Index - RingSize + 1).GetLocation() - Particle.GetLocation();
            Vertex.Position = Particle.GetLocation();
            FVector Normal = ((const FCrossVector &)ToPrev).Cross(ToNext);
            Vertex.Normal = Normal.SafeNormal();
            Vertex.U = RightU * scaleU;
            Vertex.V = Particle.GetV() * scaleV;
        }
        // The two sides between the corners, one particle on each side at a time.
        for (j = 1; j < nbV; j++) {
            INT Across = nbV * 2 + 1 - j * 2;
            {
                INT Index = i * RingSize + j;
                FESBVertex &Vertex = ItemAt(Vertices, Index);
                FESBParticle &Particle = GetParticle(Index);
                FVector ToPrev = GetParticle(Index - 1).GetLocation() - Particle.GetLocation();
                FVector ToSide = GetParticle(Index + Across).GetLocation() - Particle.GetLocation();
                FVector ToNext = GetParticle(Index + 1).GetLocation() - Particle.GetLocation();
                FVector Normal = ((const FCrossVector &)ToPrev).Cross(ToSide).SafeNormal()
                    + ((const FCrossVector &)ToSide).Cross(ToNext).SafeNormal();
                Vertex.Position = Particle.GetLocation();
                Vertex.Normal = Normal.SafeNormal();
                Vertex.U = LeftU * scaleU;
                Vertex.V = Particle.GetV() * scaleV;
            }
            {
                INT Index = i * RingSize + Across + j;
                FESBVertex &Vertex = ItemAt(Vertices, Index);
                FESBParticle &Particle = GetParticle(Index);
                FVector ToPrev = GetParticle(Index - 1).GetLocation() - Particle.GetLocation();
                FVector ToSide = GetParticle(Index - Across).GetLocation() - Particle.GetLocation();
                FVector ToNext = GetParticle(Index + 1).GetLocation() - Particle.GetLocation();
                FVector Normal = ((const FCrossVector &)ToPrev).Cross(ToSide).SafeNormal()
                    + ((const FCrossVector &)ToSide).Cross(ToNext).SafeNormal();
                Vertex.Position = Particle.GetLocation();
                Vertex.Normal = Normal.SafeNormal();
                Vertex.U = RightU * scaleU;
                Vertex.V = Particle.GetV() * scaleV;
            }
        }
        // The two corners at its end.
        {
            INT Index = i * RingSize + nbV;
            FESBVertex &Vertex = ItemAt(Vertices, Index);
            FESBParticle &Particle = GetParticle(Index);
            FVector ToPrev = GetParticle(Index - 1).GetLocation() - Particle.GetLocation();
            FVector ToNext = GetParticle(Index + 1).GetLocation() - Particle.GetLocation();
            Vertex.Position = Particle.GetLocation();
            FVector Normal = ((const FCrossVector &)ToPrev).Cross(ToNext);
            Vertex.Normal = Normal.SafeNormal();
            Vertex.U = LeftU * scaleU;
            Vertex.V = Particle.GetV() * scaleV;
        }
        {
            INT Index = i * RingSize + nbV + 1;
            FESBVertex &Vertex = ItemAt(Vertices, Index);
            FESBParticle &Particle = GetParticle(Index);
            FVector ToPrev = GetParticle(Index - 1).GetLocation() - Particle.GetLocation();
            FVector ToNext = GetParticle(Index + 1).GetLocation() - Particle.GetLocation();
            Vertex.Position = Particle.GetLocation();
            FVector Normal = ((const FCrossVector &)ToPrev).Cross(ToNext);
            Vertex.Normal = Normal.SafeNormal();
            Vertex.U = RightU * scaleU;
            Vertex.V = Particle.GetV() * scaleV;
        }
    }
    VertexRevision++;
    Owner->CollisionRadius = nbU * Owner->ULength * 0.5f;
    Owner->CollisionHeight = nbV * Owner->VLength * 0.5f;
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void *operator new(unsigned int Size, void *Where) { return Where; }
void Driver_StripDoor(void *Where)
{
    Escape(new (Where) UESBStripDoor);
}
