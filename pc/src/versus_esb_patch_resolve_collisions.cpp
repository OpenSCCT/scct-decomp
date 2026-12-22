// versus_esb_patch_resolve_collisions.cpp -- moves the soft body patch's particles out of what they hit
#include "versus_build.h"
#include "unreal_types.h"

extern "C" double sqrt(double);
#pragma intrinsic(sqrt)
inline FLOAT appSqrt(FLOAT F) { return (FLOAT)sqrt(F); }

template<class T> inline T Abs(const T A) { return A >= (T)0 ? A : -A; }

template<class T> inline T Clamp(const T X, const T Min, const T Max)
{
    return X < Min ? Min : X < Max ? X : Max;
}

struct FVector {
    FLOAT X, Y, Z;

    FVector() {}
    FVector(FLOAT InX, FLOAT InY, FLOAT InZ) : X(InX), Y(InY), Z(InZ) {}
    FVector operator-(const FVector &V) const { return FVector(X - V.X, Y - V.Y, Z - V.Z); }
    FVector operator*(FLOAT Scale) const { return FVector(X * Scale, Y * Scale, Z * Scale); }
    // The brackets are read off the bytes: they decide the order in which the products load.
    FLOAT operator|(const FVector &V) const { return X * V.X + (Y * V.Y) + Z * V.Z; }
    FVector operator*=(FLOAT Scale)
    {
        X *= Scale;
        Y *= Scale;
        Z *= Scale;
        return *this;
    }
    FVector operator+=(const FVector &V)
    {
        X += V.X;
        Y += V.Y;
        Z += V.Z;
        return *this;
    }
    FLOAT Size() const { return appSqrt(X * X + Y * Y + Z * Z); }
    __declspec(noinline) FVector BoundToCube(FLOAT Radius) const
    {
        return FVector(Clamp(X, -Radius, Radius), Clamp(Y, -Radius, Radius),
                       Clamp(Z, -Radius, Radius));
    }
};

struct FPlane : public FVector {
    FLOAT W;
};

struct FSphere : public FVector {
    FLOAT W;
};

struct FBox {
    FVector Min;
    FVector Max;
};

struct FMatrix {
    FMatrix() {}
    FLOAT M[4][4];
};

template<class T> class TArray {
public:
    T &operator()(INT Index) { return Data[Index]; }
    INT Num() const { return ArrayNum; }

    T *Data;
    INT ArrayNum;
    INT ArrayMax;
};

class UStruct;
class UObject;
struct FFieldHash;

class FName {
public:
    INT Index;
    FName() {}
    FName(INT InIndex) : Index(InIndex) {}
};

UObject *__stdcall FindFieldInHash(UStruct *Struct, FFieldHash *Hash, FName InName);

// Set while script functions may be looked up. The name is invented.
extern UBOOL GScriptFunctionLookupEnabled;

struct FFieldHash {
    INT unk_00;
};

class UFunction;
struct FStateFrame;

class UObject {
public:
    virtual ~UObject();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void ProcessEvent(UFunction *Function, void *Parms, void *Result = 0);

    UStruct *GetClass() const { return Class; }
    UObject *FindInStateOrClass(FName InName, INT Global);
    UFunction *FindFunctionChecked(FName InName, INT Global = 0);

    INT Index;
    UObject *HashNext;
    FStateFrame *StateFrame;
    BYTE unk_10[0x24 - 0x10];
    UStruct *Class;
};

class UStruct : public UObject {
public:
    BYTE unk_28[0x80 - 0x28];
    FFieldHash FieldHash;           // +0x80
    BYTE unk_84[4];
    DWORD ClassCastFlags;           // +0x88
};

struct FStateFrame {
    BYTE unk_00[0x18];
    UStruct *StateNode;             // +0x18
};

inline UObject *UObject::FindInStateOrClass(FName InName, INT Global)
{
    if (StateFrame && StateFrame->StateNode && !Global) {
        UObject *Found = FindFieldInHash(StateFrame->StateNode, &StateFrame->StateNode->FieldHash,
                                         InName);
        if (Found)
            return Found;
    }
    return FindFieldInHash(Class, &Class->FieldHash, InName);
}

inline UFunction *CastFunction(UObject *Found)
{
    return Found && (Found->GetClass()->ClassCastFlags & 0x80000) ? (UFunction *)Found : 0;
}

inline UFunction *UObject::FindFunctionChecked(FName InName, INT Global)
{
    if (!GScriptFunctionLookupEnabled)
        return 0;
    return CastFunction(FindInStateOrClass(InName, Global));
}

class AActor;
struct AActor_eventTouchedPatch_Parms { AActor *Other; };
class AActor : public UObject {
public:
    FMatrix WorldToLocal() const;
    void eventTouchedPatch(AActor *Other)
    {
        AActor_eventTouchedPatch_Parms Parms;
        Parms.Other = Other;
        ProcessEvent(FindFunctionChecked(0xaa6), &Parms, 0);
    }

    BYTE unk_28[0x8c - 0x28];
    FVector Velocity;               // +0x8c
    BYTE unk_98[0x268 - 0x98];
    FLOAT CollisionRadius;          // +0x268
    FLOAT CollisionHeight;          // +0x26c
};

struct FESBParticle {               // 0x48 bytes
    BYTE bFixed : 1;                // +0x00
    FVector Location;               // +0x04
    FVector OldLocation;            // +0x10
    BYTE unk_1c[0x48 - 0x1c];

    void Bound()
    {
        Location = Location.BoundToCube(1000.f);
        OldLocation = OldLocation.BoundToCube(1000.f);
    }
};

// An actor in the way of the patch, in the space of the patch.
struct FESBCollider {               // 0x1c bytes
    AActor *Actor;
    FVector Location;
    FVector Velocity;
};

class UESBPatch {
public:
    virtual void VirtualSlot0(); virtual void VirtualSlot1(); virtual void VirtualSlot2();
    virtual void VirtualSlot3(); virtual void VirtualSlot4(); virtual void VirtualSlot5();
    virtual void VirtualSlot6(); virtual void VirtualSlot7(); virtual void VirtualSlot8();
    virtual void VirtualSlot9(); virtual void VirtualSlot10(); virtual void VirtualSlot11();
    virtual void VirtualSlot12(); virtual void VirtualSlot13(); virtual void VirtualSlot14();
    virtual void VirtualSlot15(); virtual void VirtualSlot16(); virtual void VirtualSlot17();
    virtual void VirtualSlot18(); virtual void VirtualSlot19(); virtual void VirtualSlot20();
    virtual void VirtualSlot21(); virtual void VirtualSlot22(); virtual void VirtualSlot23();
    virtual void VirtualSlot24(); virtual void VirtualSlot25(); virtual void VirtualSlot26();
    virtual void VirtualSlot27(); virtual void VirtualSlot28(); virtual void VirtualSlot29();
    virtual void VirtualSlot30(); virtual void VirtualSlot31(); virtual void VirtualSlot32();
    virtual void ResolveCollisions();
    virtual void VirtualSlot34(); virtual void VirtualSlot35(); virtual void VirtualSlot36();
    virtual void VirtualSlot37(); virtual void VirtualSlot38(); virtual void VirtualSlot39();
    virtual void VirtualSlot40(); virtual void VirtualSlot41(); virtual void VirtualSlot42();
    virtual UBOOL CollideCylinder(INT ParticleIndex, INT ColliderIndex, FLOAT HalfHeight,
                                  FLOAT Radius);

    BYTE unk_04[0x54 - 4];
    AActor *Owner;                  // +0x54
    BYTE unk_58[0x70 - 0x58];
    TArray<FESBParticle> Particles; // +0x70
    BYTE unk_7c[0x94 - 0x7c];
    TArray<FPlane> Planes;          // +0x94
    TArray<FBox> Boxes;             // +0xa0
    TArray<FSphere> Spheres;        // +0xac
    BYTE unk_b8[0xfc - 0xb8];
    FLOAT Friction;                 // +0xfc
    BYTE unk_100[0x11c - 0x100];
    TArray<FESBCollider> Colliders; // +0x11c
};

// UESBPatch::ResolveCollisions
void UESBPatch::ResolveCollisions()
{
    FMatrix WorldToPatch = Owner->WorldToLocal();

    for (INT i = 0; i < Colliders.Num(); i++) {
        AActor *Actor = Colliders(i).Actor;
        UBOOL bHit = 0;
        for (INT j = 0; j < Particles.Num(); j++) {
            FESBParticle &Particle = Particles(j);
            if (!Particle.bFixed)
                bHit |= CollideCylinder(j, i, Actor->CollisionHeight, Actor->CollisionRadius);
        }
        if (bHit && Actor->Velocity.Size() > 0.f)
            Owner->eventTouchedPatch(Actor);
    }

    for (INT iParticle = 0; iParticle < Particles.Num(); iParticle++) {
        FESBParticle &Particle = Particles(iParticle);
        if (Particle.bFixed)
            continue;
        for (INT iPlane = 0; iPlane < Planes.Num(); iPlane++) {
            FPlane &Plane = Planes(iPlane);
            FLOAT Dist = (Particle.Location | Plane) - Plane.W;
            if (Dist < 0.f) {
                Particle.Location += FVector(Plane.X, Plane.Y, Plane.Z) * -Dist;
                Particle.OldLocation += (Particle.Location - Particle.OldLocation) * Friction;
                Particle.Bound();
            }
        }
        for (INT iBox = 0; iBox < Boxes.Num(); iBox++) {
            FBox &Box = Boxes(iBox);
            FVector ToMin = Box.Min - Particle.Location;
            FVector ToMax = Box.Max - Particle.Location;
            if (ToMin.X < 0.f && ToMin.Y < 0.f && ToMin.Z < 0.f && ToMax.X > 0.f && ToMax.Y > 0.f
                && ToMax.Z > 0.f) {
                FLOAT PushX = -ToMin.X < ToMax.X ? ToMin.X : ToMax.X;
                FLOAT PushY = -ToMin.Y < ToMax.Y ? ToMin.Y : ToMax.Y;
                FLOAT PushZ = -ToMin.Z < ToMax.Z ? ToMin.Z : ToMax.Z;
                FLOAT AbsX = Abs(PushX);
                FLOAT AbsY = Abs(PushY);
                FLOAT AbsZ = Abs(PushZ);
                if (AbsX < AbsY && AbsX < AbsZ)
                    Particle.Location.X += PushX;
                else if (AbsY < AbsZ)
                    Particle.Location.Y += PushY;
                else
                    Particle.Location.Z += PushZ;
                Particle.OldLocation += (Particle.Location - Particle.OldLocation) * Friction;
                Particle.Bound();
            }
        }
        for (INT iSphere = 0; iSphere < Spheres.Num(); iSphere++) {
            FSphere &Sphere = Spheres(iSphere);
            FVector Delta = Particle.Location - Sphere;
            FLOAT Dist = Delta.Size();
            if (Dist > 0.f && Dist < Sphere.W) {
                Delta *= (Sphere.W - Dist) / Dist;
                Particle.Location += Delta;
                Particle.OldLocation += (Particle.Location - Particle.OldLocation) * Friction;
                Particle.Bound();
            }
        }
    }
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
enum EInternal { EC_Internal };
inline void *operator new(unsigned int Size, EInternal *Where) { return Where; }
void Driver_ResolveCollisions(EInternal *Where)
{
    Escape(new (Where) UESBPatch);
}
