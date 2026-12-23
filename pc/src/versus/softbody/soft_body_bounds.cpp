// soft_body_bounds.cpp -- the box and the sphere around a soft body
#include "../build.h"
#include "../object/object_unmerged.h"

template<class T> inline T Min(const T A, const T B) { return A <= B ? A : B; }
template<class T> inline T Max(const T A, const T B) { return A >= B ? A : B; }
inline FLOAT Clamp(FLOAT Value, FLOAT Low, FLOAT High)
{
    return Value < Low ? Low : Value < High ? Value : High;
}

extern "C" double __cdecl sqrt(double);
#pragma intrinsic(sqrt)
inline FLOAT appSqrt(FLOAT Value) { return (FLOAT)sqrt(Value); }

struct FVector {
    FLOAT X;
    FLOAT Y;
    FLOAT Z;

    FVector() {}
    FVector(FLOAT InX, FLOAT InY, FLOAT InZ) : X(InX), Y(InY), Z(InZ) {}
    FVector operator+(const FVector &V) const { return FVector(X + V.X, Y + V.Y, Z + V.Z); }
    FVector operator-(const FVector &V) const { return FVector(X - V.X, Y - V.Y, Z - V.Z); }
    FVector operator*(FLOAT Scale) const { return FVector(X * Scale, Y * Scale, Z * Scale); }
    FLOAT Size() const { return appSqrt(X * X + Y * Y + Z * Z); }
    FVector BoundToCube(FLOAT Radius) const
    {
        return FVector(Clamp(X, -Radius, Radius), Clamp(Y, -Radius, Radius),
                       Clamp(Z, -Radius, Radius));
    }
};

struct FRotator {
    INT Pitch;
    INT Yaw;
    INT Roll;
};

struct FSphere : public FVector {
    FLOAT W;

    FSphere(const FVector &Center, FLOAT Radius) : FVector(Center), W(Radius) {}
    FSphere(FLOAT InX, FLOAT InY, FLOAT InZ, FLOAT InW) : FVector(InX, InY, InZ), W(InW) {}
};

struct FPlane : public FVector {
    FLOAT W;

    FPlane() {}
    FPlane(FLOAT InX, FLOAT InY, FLOAT InZ, FLOAT InW) : FVector(InX, InY, InZ), W(InW) {}
};

struct FMatrix {
    FLOAT M[4][4];

    FMatrix() {}
    FPlane TransformFPlane(const FPlane &P) const;
    FVector TransformFVector(const FVector &V) const
    {
        return TransformFPlane(FPlane(V.X, V.Y, V.Z, 1.0f));
    }
};

// Constants the engine reaches through pointers.
extern const FVector *GMath_UnitX;
extern const FVector *GMath_Zero;

// A box between two corners. An empty box has the unit vector X for its lower corner and zero for
// its upper one, which no real box can have.
struct FBox {
    FVector Min;
    FVector Max;

    FBox() {}
    FBox(INT) : Min(*GMath_UnitX), Max(*GMath_Zero) {}
    FBox(const FVector &InMin, const FVector &InMax) : Min(*GMath_UnitX), Max(*GMath_Zero)
    {
        *this += InMin;
        *this += InMax;
    }
    void Init()
    {
        Min = *GMath_UnitX;
        Max = *GMath_Zero;
    }
    UBOOL IsValid() const { return Min.X - Max.X != 1.0f; }
    const FVector &GetExtrema(INT i) const { return (&Min)[i]; }
    FBox &operator+=(const FVector &Other)
    {
        if (IsValid()) {
            Min.X = ::Min(Min.X, Other.X);
            Min.Y = ::Min(Min.Y, Other.Y);
            Min.Z = ::Min(Min.Z, Other.Z);
            Max.X = ::Max(Max.X, Other.X);
            Max.Y = ::Max(Max.Y, Other.Y);
            Max.Z = ::Max(Max.Z, Other.Z);
        } else {
            Max = Other;
            Min = Max;
        }
        return *this;
    }
    FBox &operator+=(const FBox &Other)
    {
        if (IsValid()) {
            Min.X = ::Min(Min.X, Other.Min.X);
            Min.Y = ::Min(Min.Y, Other.Min.Y);
            Min.Z = ::Min(Min.Z, Other.Min.Z);
            Max.X = ::Max(Max.X, Other.Max.X);
            Max.Y = ::Max(Max.Y, Other.Max.Y);
            Max.Z = ::Max(Max.Z, Other.Max.Z);
        } else {
            *this = Other;
        }
        return *this;
    }
    __forceinline FBox ExpandBy(FLOAT W) const
    {
        return FBox(Min - FVector(W, W, W), Max + FVector(W, W, W));
    }
    FBox TransformBy(const FMatrix &M) const
    {
        FBox NewBox(0);
        for (INT i = 0; i < 2; i++)
            for (INT j = 0; j < 2; j++)
                for (INT k = 0; k < 2; k++)
                    NewBox += M.TransformFVector(
                        FVector(GetExtrema(i).X, GetExtrema(j).Y, GetExtrema(k).Z));
        return NewBox;
    }
    FVector GetCenter() const { return (Min + Max) * 0.5f; }
    FVector GetExtent() const { return (Max - Min) * 0.5f; }
};

class FArray {
public:
    void *Data;
    INT ArrayNum;
    INT ArrayMax;
};

template<class T> class TArray : public FArray {
public:
    INT Num() const { return ArrayNum; }
    T &operator()(INT Index) { return ((T *)Data)[Index]; }
};

class FCollisionOctreeA {
public:
    void AddActor(class AActor *Actor);                     // RVA 0x1198a0
    // FAKEMATCH: the original is an ordinary member (0x119a20); __stdcall stands for the convention
    // the link chose for it.
    void __stdcall RemoveActor(class AActor *Actor);
};

class ULevel : public UObject {
public:
    BYTE unk_28[0x3a48 - 0x28];
    FCollisionOctreeA *Hash;
};

class UPrimitive : public UObject {
public:
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    // The name is a guess.
    virtual FBox GetRenderBoundingBox(const AActor *Owner);

    FBox BoundingBox;
    FSphere BoundingSphere;
};

class AActor : public UObject {
public:
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual UPrimitive *GetPrimitive();

    FMatrix WorldToLocal() const;                           // RVA 0x9e3b0
    FMatrix &LocalToWorld(FMatrix &Result) const;           // RVA 0x9e5b0

    BYTE unk_28[0x80 - 0x28];
    FVector Location;
    BYTE unk_8c[0xb0 - 0x8c];
    FVector DrawScale3D;
    FVector PrePivot;
    BYTE unk_c8[0xe0 - 0xc8];
    FRotator Rotation;
    BYTE unk_ec[0x1a4 - 0xec];
    ULevel *XLevel;
    BYTE unk_1a8[0x23c - 0x1a8];
    FLOAT DrawScale;
    BYTE unk_240[0x268 - 0x240];
    FLOAT CollisionRadius;
    BYTE unk_26c[0x2f0 - 0x26c];
    DWORD unk_2f0_0 : 12;
    DWORD bCollideActors : 1;
};

// One mass point of the body.
struct FESBParticle {
    DWORD Flags;
    FVector Location;
    FVector OldLocation;
    BYTE unk_1c[0x48 - 0x1c];
};

// An actor hung on the body.
struct FSBAttachment {
    AActor *Actor;
    INT Hook;
    INT TargetX;
    INT TargetZ;
};

class UESoftBody : public UPrimitive {
public:
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void UpdateBounds();

    BYTE unk_50[0x54 - 0x50];
    AActor *Owner;
    FBox LocalBox;
    TArray<FESBParticle> Particles;
    BYTE unk_7c[0x88 - 0x7c];
    TArray<FSBAttachment> Attachments;
};

// UESoftBody::UpdateBounds
void UESoftBody::UpdateBounds()
{
    ULevel *Level = Owner->XLevel;
    if (Owner->bCollideActors && Level && Level->Hash)
        Level->Hash->RemoveActor(Owner);

    LocalBox.Init();
    for (INT i = 0; i < Particles.Num(); i++) {
        Particles(i).Location = Particles(i).Location.BoundToCube(1000.0f);
        Particles(i).OldLocation = Particles(i).OldLocation.BoundToCube(1000.0f);
        LocalBox += Particles(i).Location;
    }
    LocalBox = LocalBox.ExpandBy(Owner->CollisionRadius);
    BoundingBox = LocalBox;

    FMatrix WorldToLocal = Owner->WorldToLocal();
    for (INT i = 0; i < Attachments.Num(); i++) {
        AActor *Actor = Attachments(i).Actor;
        FMatrix LocalToWorld;
        Actor->LocalToWorld(LocalToWorld);
        UPrimitive *Primitive = Actor->GetPrimitive();
        if (Primitive) {
            FBox Box = Primitive->GetRenderBoundingBox(Actor)
                           .TransformBy(LocalToWorld)
                           .TransformBy(WorldToLocal);
            BoundingBox += Box;
        }
    }

    FVector Extent;
    FVector Center;
    Extent = BoundingBox.GetExtent();
    Center = BoundingBox.GetCenter();
    BoundingSphere = FSphere(Center.X, Center.Y, Center.Z, Extent.Size());

    if (Owner->bCollideActors && Level && Level->Hash)
        Level->Hash->AddActor(Owner);
}

// Scaffolding for the link, not part of the unit: LocalToWorld is recorded on its own, and
// AddActor's body only gives the call the register convention retail has.
struct FGlobalMath {
    void SinCos(INT Angle, FLOAT *Sine, FLOAT *Cosine);
};
extern FGlobalMath GMath;
FMatrix &AActor::LocalToWorld(FMatrix &Result) const
{
    FLOAT SR, SP, SY;
    FLOAT CR, CP, CY;
    GMath.SinCos(Rotation.Yaw, &SY, &CY);
    GMath.SinCos(Rotation.Pitch, &SP, &CP);
    GMath.SinCos(Rotation.Roll, &SR, &CR);

    FLOAT LX = Location.X, LY = Location.Y, LZ = Location.Z;
    FLOAT PX = PrePivot.X, PY = PrePivot.Y, PZ = PrePivot.Z;
    FLOAT DX = DrawScale3D.X * DrawScale;
    FLOAT DY = DrawScale3D.Y * DrawScale;
    FLOAT DZ = DrawScale3D.Z * DrawScale;

    FLOAT CPSY = CP * SY, CPCY = CP * CY;
    Result.M[0][0] = CPCY * DX;
    Result.M[0][1] = CPSY * DX;
    Result.M[0][2] = SP * DX;
    Result.M[0][3] = 0.f;
    FLOAT SRSP = SR * SP, SRSPSY = SRSP * SY, CRSY = CR * SY, CRCY = CR * CY, SRCP = SR * CP,
           SRCY = SR * CY, SRCYSP = SRCY * SP;
    Result.M[1][0] = (SRCYSP - CRSY) * DY;
    Result.M[1][1] = (CRCY + SRSPSY) * DY;
    Result.M[1][2] = -(SRCP * DY);
    Result.M[1][3] = 0.f;
    FLOAT SRSY = SR * SY, CRCYSP = CRCY * SP, CRSYSP = CRSY * SP, CRCP = CR * CP;
    Result.M[2][0] = -(CRCYSP + SRSY) * DZ;
    Result.M[2][1] = (SRCY - CRSYSP) * DZ;
    Result.M[2][2] = CRCP * DZ;
    Result.M[2][3] = 0.f;
    Result.M[3][3] = 1.f;
    FLOAT TX = DX * PX, TY = DY * PY, TZ = DZ * PZ;
    Result.M[3][0] = LX - TX * CPCY + (CRSY - SRCYSP) * TY + (CRCYSP + SRSY) * TZ;
    Result.M[3][1] = LY - ((SRCY - CRSYSP) * TZ + (CRCY + SRSPSY) * TY + TX * CPSY);
    Result.M[3][2] = LZ - (TX * SP - TY * SRCP + TZ * CRCP);
    return Result;
}

// FAKEMATCH: the original is 0x1198a0, matched in collision/octree_add_actor.cpp. This body only
// gives the call its register convention. FilterActor and the conditions are invented.
void FilterActor(AActor *Actor, FCollisionOctreeA *Hash, const FBox &Box);
void FCollisionOctreeA::AddActor(AActor *Actor)
{
    if (!Actor || Actor->bCollideActors)
        return;
    if (Actor->XLevel)
        RemoveActor(Actor);
    UPrimitive *Primitive = Actor->GetPrimitive();
    Primitive->BoundingBox = Primitive->GetRenderBoundingBox(Actor);
    Primitive->BoundingBox = Primitive->BoundingBox.TransformBy(*(FMatrix *)&Actor->Location);
    if (Actor->Location.X < Actor->CollisionRadius)
        FilterActor(Actor, this, Primitive->BoundingBox);
    else
        FilterActor(Actor->XLevel ? Actor : 0, this, Primitive->BoundingBox);
}
void Escape(void *);
void Driver_UpdateBounds(UESoftBody *Body, FBox *Boxes, FMatrix *M)
{
    Escape(&GMath_UnitX);
    Escape(&GMath_Zero);
    Body->UpdateBounds();
    Boxes[0] += Boxes[1];
    Boxes[2] += Boxes[3];
    Body->Owner->LocalToWorld(M[0]);
    Body->Owner->XLevel->Hash->AddActor(Body->Owner);
}
