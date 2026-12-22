// versus_soft_body_constructors.cpp -- the two constructors of UESoftBody
#include "versus_engine_math.h"
#include "versus_script_object_types.h"

extern "C" __declspec(dllimport) int __cdecl rand(void);

#define RAND_MAX 0x7fff
inline FLOAT appFrand()
{
    FLOAT Fraction = rand() * (1.0f / (RAND_MAX + 1));
    return Fraction;
}

extern const FVector &GMath_UnitX;
extern const FVector &GMath_Zero;

// A box between two corners. An empty box has the unit vector X for its lower corner and zero for
// its upper one, which no real box can have.
struct FBoundingBox {
    FVector Min;
    FVector Max;

    FBoundingBox() : Min(GMath_UnitX), Max(GMath_Zero) {}
    // Only marks the box empty.
    FBoundingBox(INT)
    {
        Min.X = 1.0f;
        Max.X = 0.0f;
    }
};

struct FSphere : public FVector {
    FLOAT W;

    FSphere() {}
    FSphere(INT) : FVector(0, 0, 0), W(0) {}
};

struct FESBArray {
    void *Data;
    INT ArrayNum;
    INT ArrayMax;

    FESBArray() : Data(0), ArrayNum(0), ArrayMax(0) {}
};

class AActor : public UObject {
public:
    BYTE unk_28[0x80 - 0x28];
    FVector Location;              // +0x80
    BYTE unk_8c[0xe0 - 0x8c];
    FRotator Rotation;             // +0xe0
};

class UPrimitive : public UObject {
public:
    UPrimitive() : BoundingSphere(0) {}
    virtual ~UPrimitive();

    FBoundingBox Box;              // +0x28
    FSphere BoundingSphere;        // +0x40
};

class UESoftBody : public UPrimitive {
public:
    UESoftBody();
    UESoftBody(AActor *InOwner);
    virtual ~UESoftBody();

    static INT CurrentVersion;

    INT Version;                   // +0x50
    AActor *Owner;                 // +0x54
    FBoundingBox Bounds;            // +0x58
    FESBArray Particles;           // +0x70
    FESBArray Links;               // +0x7c
    FESBArray Attachments;         // +0x88
    FESBArray CollisionPlanes;     // +0x94
    FESBArray CollisionBoxes;      // +0xa0
    FESBArray CollisionSpheres;    // +0xac
    BYTE unk_b8[0x100 - 0xb8];
    INT NumIterations;             // +0x100
    INT NumNormalizeIterations;    // +0x104
    BYTE unk_108[0x114 - 0x108];
    FLOAT WindPhaseU;              // +0x114
    FLOAT WindPhaseV;              // +0x118
    FESBArray Colliders;           // +0x11c
    FLOAT LastTime;                // +0x128
    FLOAT DeltaTime;               // +0x12c
    FLOAT SmoothDeltaTime;         // +0x130
    FLOAT HitDamping;              // +0x134
    BYTE unk_138[0x13c - 0x138];
    FVector OldOwnerLocation;      // +0x13c
    FRotator OldOwnerRotation;     // +0x148
    INT BulletHitFactor;           // +0x154
    UBOOL SpotsLitBothSides;       // +0x158
};

// UESoftBody::UESoftBody
UESoftBody::UESoftBody() : Bounds(0)
{
    WindPhaseU = appFrand() * 256.0f;
    WindPhaseV = appFrand() * 256.0f;
    LastTime = -10.0f;
    DeltaTime = 0.03333f;
    SmoothDeltaTime = 0.03333f;
    HitDamping = 1.0f;
    BulletHitFactor = 25;
    SpotsLitBothSides = 1;
}

// UESoftBody::UESoftBody, for the actor that shows the body
UESoftBody::UESoftBody(AActor *InOwner) : Bounds(0)
{
    Version = CurrentVersion;
    NumIterations = 1;
    NumNormalizeIterations = 1;
    WindPhaseU = appFrand() * 256.0f;
    WindPhaseV = appFrand() * 256.0f;
    LastTime = -10.0f;
    DeltaTime = 0.03333f;
    SmoothDeltaTime = 0.03333f;
    Owner = InOwner;
    OldOwnerRotation = InOwner->Rotation;
    OldOwnerLocation = InOwner->Location;
    HitDamping = 1.0f;
    BulletHitFactor = 25;
    SpotsLitBothSides = 1;
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void *operator new(unsigned int Size, void *Where) { return Where; }
void Driver_Construct(void **Where, AActor *Owner)
{
    if (Where[0])
        Escape(new (Where[0]) UESoftBody);
    if (Where[1])
        Escape(new (Where[1]) UESoftBody(Owner));
}
