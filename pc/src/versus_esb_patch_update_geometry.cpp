// versus_esb_patch_update_geometry.cpp -- the soft body patch rebuilds its vertices and indices

#include "versus_engine_math.h"

extern const FVector &GMath_Zero;                           // a member of GMath, 0x10ccacc0

// 0x50d30, a function of its own that retail expands here. The brackets in the last line are
// inferred from the operand order of the expanded copies.
inline FVector FVector::SafeNormal() const
{
    FLOAT SquareSum = X * X + Y * Y + Z * Z;
    if (SquareSum < 1.e-8f)
        return GMath_Zero;
    FLOAT Scale = 1.f / appSqrt(SquareSum);
    return FVector((X * Scale), (Y * Scale), (Z * Scale));
}

class FMalloc {
public:
    virtual void *Malloc(DWORD Count, const TCHAR *Tag);
    virtual void *Realloc(void *Original, DWORD Count, const TCHAR *Tag);
    virtual void Free(void *Original);
};
extern FMalloc *GMalloc;

class FArray {
public:
    INT Add(INT Count, INT ElementSize);
    INT Num() const { return ArrayNum; }

    void *Data;
    INT ArrayNum;
    INT ArrayMax;
};

template<class T> class TArray : public FArray {
public:
    T &operator[](INT Index) { return ((T *)Data)[Index]; }
    T &operator()(INT Index) { return (*this)[Index]; }
    INT Add(INT Count) { return FArray::Add(Count, sizeof(T)); }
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

struct FESBParticle {            // 0x48 bytes
    BYTE bFixed : 1;             // +0x00
    FVector Location;            // +0x04
    FVector OldLocation;         // +0x10
    FVector Acceleration;        // +0x1c
    FVector ConstantForce;       // +0x28
    FVector Force;               // +0x34
    FLOAT U, V;                  // +0x40

    const FVector &GetLocation() const { return Location; }
};

struct FESBVertex {              // 0x20 bytes
    FVector Position;            // +0x00
    FVector Normal;              // +0x0c
    FLOAT U, V;                  // +0x18
};

class FESBVertexStream {
public:
    virtual ~FESBVertexStream();

    TArray<FESBVertex> Vertices; // +0x04
    BYTE unk_10[8];
    INT Revision;                // +0x18
};

class FESBIndexBuffer {
public:
    virtual ~FESBIndexBuffer();

    TArray<_WORD> Indices;       // +0x04
    BYTE unk_10[8];
    INT Revision;                // +0x18
};

// SoftBody.ESBPatchActor; the members have their script names.
class AESBPatchActor {
public:
    BYTE unk_000[0x268];
    FLOAT CollisionRadius;       // +0x268
    FLOAT CollisionHeight;       // +0x26c
    BYTE unk_270[0x398 - 0x270];
    FLOAT scaleU, scaleV;        // +0x398
    FLOAT ULength, VLength;      // +0x3a0
    BYTE unk_3a8[0x3b0 - 0x3a8];
    INT nbU, nbV;                // +0x3b0
};

class UESBPatch {
public:
    virtual void UpdateGeometry();

    BYTE unk_04[0x54 - 4];
    AESBPatchActor *Owner;            // +0x54
    BYTE unk_58[0x70 - 0x58];
    TArray<FESBParticle> Particles;   // +0x70
    BYTE unk_7c[0x16c - 0x7c];
    FESBVertexStream VertexStream;    // +0x16c
    FESBIndexBuffer IndexBuffer;      // +0x188
};

// UESBPatch::UpdateGeometry (0x1fef20, vtable slot 22; the name is invented). Lays one vertex on
// every particle of the patch. A normal is the sum of the unit normals of the grid cells round
// the particle: four inside, two along an edge, one at a corner.
//
// The blocks keep the loop variables apart, which this compiler otherwise leaves in scope. The
// brackets round Particle.U and Particle.V, GetLocation and the names NumIndices, First, Indices,
// Width and Height are inferred from operand order; no string or symbol shows them.
void UESBPatch::UpdateGeometry()
{
    INT NbU = Owner->nbU;
    INT NbV = Owner->nbV;
    FLOAT ScaleU = Owner->scaleU;
    FLOAT ScaleV = Owner->scaleV;
    INT NumVertices = (NbU + 1) * (NbV + 1);
    FVector Up, Down, Left, Right, Normal;
    INT Index;

    if (IndexBuffer.Indices.Num() == 0) {
        INT NumIndices = NbV * NbU * 6;
        TArray<_WORD> &Indices = IndexBuffer.Indices;
        Indices.Add(NumIndices);
        INT n = 0;
        for (INT y = 0; y < NbV; y++) {
            INT First = y * (NbU + 1);
            for (INT x = 0; x < NbU; x++) {
                INT Corner = First + x;
                Indices(n++) = Corner;
                Indices(n++) = Corner + NbU + 1;
                Indices(n++) = Corner + 1;
                Indices(n++) = Corner + 1;
                Indices(n++) = Corner + NbU + 1;
                Indices(n++) = Corner + NbU + 1 + 1;
            }
        }
        IndexBuffer.Revision++;
    }

    VertexStream.Vertices.Empty();
    VertexStream.Vertices.Add(NumVertices);

    {
        for (INT y = 1; y < NbV; y++) {
            for (INT x = 1; x < NbU; x++) {
                INT Index = y * (NbU + 1) + x;
                FESBVertex &Vertex = VertexStream.Vertices(Index);
                FESBParticle &Particle = Particles(Index);
                Up = Particles(Index - (NbU + 1)).Location - Particle.GetLocation();
                Right = Particles(Index + 1).Location - Particle.GetLocation();
                Down = Particles(Index + (NbU + 1)).Location - Particle.GetLocation();
                Left = Particles(Index - 1).Location - Particle.GetLocation();
                Normal = (Up ^ Right).SafeNormal() + (Right ^ Down).SafeNormal()
                         + (Down ^ Left).SafeNormal() + (Left ^ Up).SafeNormal();
                Vertex.Position = Particle.GetLocation();
                Vertex.Normal = Normal.SafeNormal();
                Vertex.U = (Particle.U) * ScaleU;
                Vertex.V = (Particle.V) * ScaleV;
            }
        }
    }
    {
        for (INT x = 1; x < NbU; x++) {
            FESBVertex &Vertex = VertexStream.Vertices(x);
            FESBParticle &Particle = Particles(x);
            Right = Particles(x + 1).Location - Particle.GetLocation();
            Down = Particles(x + (NbU + 1)).Location - Particle.GetLocation();
            Left = Particles(x - 1).Location - Particle.GetLocation();
            Normal = (Right ^ Down).SafeNormal() + (Down ^ Left).SafeNormal();
            Vertex.Position = Particle.GetLocation();
            Vertex.Normal = Normal.SafeNormal();
            Vertex.U = (Particle.U) * ScaleU;
            Vertex.V = (Particle.V) * ScaleV;
        }
    }
    {
        for (INT x = 1; x < NbU; x++) {
            INT Index = NbV * (NbU + 1) + x;
            FESBVertex &Vertex = VertexStream.Vertices(Index);
            FESBParticle &Particle = Particles(Index);
            Left = Particles(Index - 1).Location - Particle.GetLocation();
            Up = Particles(Index - (NbU + 1)).Location - Particle.GetLocation();
            Right = Particles(Index + 1).Location - Particle.GetLocation();
            Normal = (Left ^ Up).SafeNormal() + (Up ^ Right).SafeNormal();
            Vertex.Position = Particle.GetLocation();
            Vertex.Normal = Normal.SafeNormal();
            Vertex.U = (Particle.U) * ScaleU;
            Vertex.V = (Particle.V) * ScaleV;
        }
    }
    {
        for (INT y = 1; y < NbV; y++) {
            INT Index = y * (NbU + 1);
            FESBVertex &Vertex = VertexStream.Vertices(Index);
            FESBParticle &Particle = Particles(Index);
            Up = Particles(Index - (NbU + 1)).Location - Particle.GetLocation();
            Right = Particles(Index + 1).Location - Particle.GetLocation();
            Down = Particles(Index + (NbU + 1)).Location - Particle.GetLocation();
            Normal = (Up ^ Right).SafeNormal() + (Right ^ Down).SafeNormal();
            Vertex.Position = Particle.GetLocation();
            Vertex.Normal = Normal.SafeNormal();
            Vertex.U = (Particle.U) * ScaleU;
            Vertex.V = (Particle.V) * ScaleV;
        }
    }
    {
        for (INT y = 1; y < NbV; y++) {
            INT Index = y * (NbU + 1) + NbU;
            FESBVertex &Vertex = VertexStream.Vertices(Index);
            FESBParticle &Particle = Particles(Index);
            Down = Particles(Index + (NbU + 1)).Location - Particle.GetLocation();
            Left = Particles(Index - 1).Location - Particle.GetLocation();
            Up = Particles(Index - (NbU + 1)).Location - Particle.GetLocation();
            Normal = (Down ^ Left).SafeNormal() + (Left ^ Up).SafeNormal();
            Vertex.Position = Particle.GetLocation();
            Vertex.Normal = Normal.SafeNormal();
            Vertex.U = (Particle.U) * ScaleU;
            Vertex.V = (Particle.V) * ScaleV;
        }
    }
    {
        Index = 0;
        FESBVertex &Vertex = VertexStream.Vertices(Index);
        FESBParticle &Particle = Particles(Index);
        Right = Particles(Index + 1).Location - Particle.GetLocation();
        Down = Particles(Index + (NbU + 1)).Location - Particle.GetLocation();
        Vertex.Position = Particle.GetLocation();
        Vertex.Normal = (Right ^ Down).SafeNormal();
        Vertex.U = (Particle.U) * ScaleU;
        Vertex.V = (Particle.V) * ScaleV;
    }
    {
        Index = NbU;
        FESBVertex &Vertex = VertexStream.Vertices(Index);
        FESBParticle &Particle = Particles(Index);
        Down = Particles(Index + (NbU + 1)).Location - Particle.GetLocation();
        Left = Particles(Index - 1).Location - Particle.GetLocation();
        Vertex.Position = Particle.GetLocation();
        Vertex.Normal = (Down ^ Left).SafeNormal();
        Vertex.U = (Particle.U) * ScaleU;
        Vertex.V = (Particle.V) * ScaleV;
    }
    {
        Index = NbV * (NbU + 1);
        FESBVertex &Vertex = VertexStream.Vertices(Index);
        FESBParticle &Particle = Particles(Index);
        Up = Particles(Index - (NbU + 1)).Location - Particle.GetLocation();
        Right = Particles(Index + 1).Location - Particle.GetLocation();
        Vertex.Position = Particle.GetLocation();
        Vertex.Normal = (Up ^ Right).SafeNormal();
        Vertex.U = (Particle.U) * ScaleU;
        Vertex.V = (Particle.V) * ScaleV;
    }
    {
        Index += NbU;
        FESBVertex &Vertex = VertexStream.Vertices(Index);
        FESBParticle &Particle = Particles(Index);
        Left = Particles(Index - 1).Location - Particle.GetLocation();
        Up = Particles(Index - (NbU + 1)).Location - Particle.GetLocation();
        Vertex.Position = Particle.GetLocation();
        Vertex.Normal = (Left ^ Up).SafeNormal();
        Vertex.U = (Particle.U) * ScaleU;
        Vertex.V = (Particle.V) * ScaleV;
    }

    VertexStream.Revision++;
    FLOAT Width = NbU * Owner->ULength;
    Owner->CollisionRadius = Width * 0.5f;
    FLOAT Height = NbV * Owner->VLength;
    Owner->CollisionHeight = Height * 0.5f;
}
