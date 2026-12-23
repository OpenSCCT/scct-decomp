// versus_esb_patch.h -- the soft body patch: its particles, its colliders and its virtual functions
//
// Every member name is inferred from what the code does with the member.
#ifndef VERSUS_ESB_PATCH_H
#define VERSUS_ESB_PATCH_H

typedef int INT;
typedef float FLOAT;
typedef unsigned char BYTE;
typedef unsigned long DWORD;
typedef DWORD UBOOL;

extern "C" double sqrt(double);
#pragma intrinsic(sqrt)
inline FLOAT appSqrt(FLOAT F) { return (FLOAT)sqrt(F); }
inline FLOAT Clamp(FLOAT V, FLOAT Lo, FLOAT Hi) { return V < Lo ? Lo : V < Hi ? V : Hi; }

struct FVector
{
    FLOAT X, Y, Z;
    FVector() {}
    FVector(FLOAT InX, FLOAT InY, FLOAT InZ) : X(InX), Y(InY), Z(InZ) {}
    FVector operator+(const FVector &V) const { return FVector(X + V.X, Y + V.Y, Z + V.Z); }
    FVector operator-(const FVector &V) const { return FVector(X - V.X, Y - V.Y, Z - V.Z); }
    FVector operator*(FLOAT S) const { return FVector(X * S, Y * S, Z * S); }
    FVector operator+=(const FVector &V) { X += V.X; Y += V.Y; Z += V.Z; return *this; }
    FLOAT operator|(const FVector &V) const { return X * V.X + Y * V.Y + Z * V.Z; }
    UBOOL operator==(const FVector &V) const { return X == V.X && Y == V.Y && Z == V.Z; }
    UBOOL operator!=(const FVector &V) const { return X != V.X || Y != V.Y || Z != V.Z; }
    FVector UnsafeNormal() const
    {
        FLOAT Scale = 1.0f / appSqrt(X * X + Y * Y + Z * Z);
        return FVector(X * Scale, Y * Scale, Z * Scale);
    }
    FVector SafeNormal() const;
    FVector BoundToCube(FLOAT Radius) const
    {
        return FVector(Clamp(X, -Radius, Radius), Clamp(Y, -Radius, Radius),
                       Clamp(Z, -Radius, Radius));
    }
};


extern const FVector *GMath_Zero;
#define ZeroVector_Ref (*GMath_Zero)

struct FESBParticle            // 0x48 bytes
{
    BYTE    Flags;             // 0x00, bit 0 = fixed
    FVector Location;          // 0x04
    FVector OldLocation;       // 0x10
    FVector Acceleration;      // 0x1c
    FVector ConstantForce;     // 0x28
    FVector Force;             // 0x34
    BYTE    unk_40[8];
};

struct FESBCollider            // 0x1c bytes
{
    INT     Type;              // 0x00
    FVector Location;          // 0x04
    BYTE    Data[0x0c];        // 0x10, passed to NotifyCollision
};

struct FESBPatchTemplate { BYTE unk_0[0x27c]; FLOAT Mass; };

class UESBPatch
{
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38();
    virtual void AccumulateForces();       // 39, 0x9b040
    virtual void Verlet();                 // 40, 0x9b130
    virtual void TimeStep();               // 41, 0x9b2d0
    virtual void SatisfyConstraints();     // 42 (0xa8)
    virtual UBOOL CollideCylinder(INT ParticleIndex, INT ColliderIndex, FLOAT HalfHeight, FLOAT Radius); // 43, 0x9b310
    virtual UBOOL CollideCapsule(INT ParticleIndex, INT ColliderIndex, const FVector &Start, const FVector &End, FLOAT Radius); // 44, 0x9b4a0
    virtual void Integrate();              // 45 (0xb4)
    virtual void v46(); virtual void v47();
    virtual void NotifyCollision(INT ParticleIndex, BYTE *ColliderData); // 48 (0xc0)

    BYTE  unk_4[0x54 - 4];
    FESBPatchTemplate *Template;   // 0x54
    BYTE  unk_58[0x70 - 0x58];
    FESBParticle *Particles;       // 0x70 (TArray data)
    INT   NumParticles;            // 0x74
    BYTE  unk_78[0xb8 - 0x78];
    FVector Gravity;               // 0xb8
    BYTE  unk_c4[0x100 - 0xc4];
    INT   NumIterations;           // 0x100
    BYTE  unk_104[0x108 - 0x104];
    INT   SizeX;                   // 0x108
    INT   SizeY;                   // 0x10c
    FLOAT Damping;                 // 0x110
    BYTE  unk_114[0x118 - 0x114];
    BYTE  unk_118[0x11c - 0x118];
    FESBCollider *Colliders;       // 0x11c
    BYTE  unk_120[0x12c - 0x120];
    FLOAT DeltaTime;               // 0x12c
};

FLOAT PointSegmentDist_52400(const FVector &Start, const FVector &End, const FVector &Point,
                             FLOAT &T);

#endif
