// versus_soft_body_attachments.cpp -- moving the actors that hang on a soft body
#include "versus_build.h"
#include "versus_unreal_object.h"

extern "C" double __cdecl sqrt(double);
#pragma intrinsic(sqrt)

inline FLOAT appSqrt(FLOAT Value) { return (FLOAT)sqrt(Value); }
inline INT Abs(INT Value) { return Value < 0 ? -Value : Value; }
inline FLOAT Abs(FLOAT Value) { return Value >= 0.0f ? Value : -Value; }
template<class T> inline void Exchange(T &A, T &B)
{
    const T Temp = A;
    A = B;
    B = Temp;
}

struct FVector {
    FLOAT X;
    FLOAT Y;
    FLOAT Z;

    FVector() {}
    FVector(FLOAT InX, FLOAT InY, FLOAT InZ) : X(InX), Y(InY), Z(InZ) {}
    FVector(const FVector &V) : X(V.X), Y(V.Y), Z(V.Z) {}
    FVector operator-(const FVector &V) const { return FVector(X - V.X, Y - V.Y, Z - V.Z); }
    FVector operator-() const { return FVector(-X, -Y, -Z); }
    FVector operator*(FLOAT Scale) const { return FVector(X * Scale, Y * Scale, Z * Scale); }
    FVector operator^(const FVector &V) const
    {
        return FVector(Y * V.Z - Z * V.Y, Z * V.X - X * V.Z, X * V.Y - Y * V.X);
    }
    FLOAT operator|(const FVector &V) const { return X * V.X + Y * V.Y + Z * V.Z; }
    UBOOL IsZero() const { return X == 0.0f && Y == 0.0f && Z == 0.0f; }
    FLOAT Size() const { return appSqrt(X * X + Y * Y + Z * Z); }
    FVector UnsafeNormal() const
    {
        FLOAT Scale = 1.0f / Size();
        return FVector(X * Scale, Y * Scale, Z * Scale);
    }
};

struct FPlane : public FVector {
    FLOAT W;

    FPlane() {}
    FPlane(FLOAT InX, FLOAT InY, FLOAT InZ, FLOAT InW) : FVector(InX, InY, InZ), W(InW) {}
};

struct FRotator {
    INT Pitch;
    INT Yaw;
    INT Roll;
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

struct FCoords {
    FVector Origin;
    FVector XAxis;
    FVector YAxis;
    FVector ZAxis;

    FCoords() {}
    FCoords(const FVector &InOrigin, const FVector &InX, const FVector &InY, const FVector &InZ)
        : Origin(InOrigin), XAxis(InX), YAxis(InY), ZAxis(InZ)
    {
    }
    FRotator OrthoRotation() const;                         // RVA 0x50770
};

// Set once at start-up.
extern const FVector &GMath_Zero;

template<class T> class TArray {
public:
    T *Data;
    INT ArrayNum;
    INT ArrayMax;

    INT Num() const { return ArrayNum; }
    T &operator()(INT Index) { return Data[Index]; }
};

// What a trace or a move ran into.
struct FCheckResult {
    FCheckResult *Next;
    class AActor *Actor;
    FVector Location;
    FVector Normal;
    class UPrimitive *Primitive;
    FLOAT Time;
    INT Item;
    class UMaterial *Material;
    INT unk_30;
    INT unk_34;

    FCheckResult(FLOAT InTime, FCheckResult *InNext = 0)
        : Next(InNext), Actor(0), Location(GMath_Zero), Normal(GMath_Zero), Primitive(0),
          Time(InTime), Item(-1), Material(0), unk_34(0)
    {
    }
};

class ULevel : public UObject {
public:
    // RVA 0x11b780
    UBOOL MoveActor(AActor *Actor, const FVector &Delta, const FRotator &NewRotation,
                    FCheckResult &Hit, UBOOL bTest = 0, UBOOL bIgnorePawns = 0,
                    UBOOL bIgnoreBases = 0, UBOOL bNoFail = 0, UBOOL bExtra = 0);
};

class AActor : public UObject {
public:
    FMatrix &LocalToWorld(FMatrix &Result) const;           // RVA 0x9e5b0

    BYTE unk_28[0x80 - 0x28];
    FVector Location;
    BYTE unk_8c[0x108 - 0x8c];
    AActor *Base;
    BYTE unk_10c[0x1a4 - 0x10c];
    ULevel *XLevel;
};

// One mass point of the body.
struct FESBParticle {
    DWORD Flags;
    FVector Location;
    BYTE unk_10[0x48 - 0x10];
};

// An actor hung on the body: the particle it hangs on and the two it lines up with. A negative
// index turns the axis around.
struct FSBAttachment {
    AActor *Actor;
    INT Hook;
    INT TargetX;
    INT TargetZ;
};

class UESoftBody : public UObject {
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
    virtual void UpdateAttachments();

    BYTE unk_28[0x54 - 0x28];
    AActor *Owner;
    BYTE unk_58[0x70 - 0x58];
    TArray<FESBParticle> Particles;
    BYTE unk_7c[0x88 - 0x7c];
    TArray<FSBAttachment> Attachments;
    BYTE unk_94[0xf0 - 0x94];
    UBOOL AttachPreferX;
    UBOOL AttachFlipZ;
};

// UESoftBody::UpdateAttachments
void UESoftBody::UpdateAttachments()
{
    for (INT i = 0; i < Attachments.Num(); i++) {
        FSBAttachment &Attachment = Attachments(i);
        AActor *Actor = Attachment.Actor;
        Actor->Base = Owner;
        ULevel *Level = Actor->XLevel;
        FCheckResult Hit(1.0f);
        FMatrix LocalToWorld;
        Owner->LocalToWorld(LocalToWorld);
        FVector Delta(GMath_Zero);
        FCoords Coords(Delta, Delta, Delta, Delta);

        FVector Hook = LocalToWorld.TransformFVector(Particles(Attachment.Hook).Location);
        Delta = Hook - Actor->Location;

        if (Attachment.TargetX && Abs(Attachment.TargetX) < Particles.Num()) {
            Coords.XAxis =
                LocalToWorld.TransformFVector(Particles(Abs(Attachment.TargetX)).Location) - Hook;
            if (Coords.XAxis.IsZero())
                Coords.XAxis.X = 1.0f;
            else
                Coords.XAxis = Coords.XAxis.UnsafeNormal();
        } else {
            Coords.XAxis.X = 1.0f;
        }
        if (Attachment.TargetX < 0)
            Coords.XAxis = -Coords.XAxis;

        if (Attachment.TargetZ && Abs(Attachment.TargetZ) < Particles.Num()) {
            Coords.ZAxis =
                LocalToWorld.TransformFVector(Particles(Abs(Attachment.TargetZ)).Location) - Hook;
            if (Coords.ZAxis.IsZero())
                Coords.ZAxis.Z = 1.0f;
            else
                Coords.ZAxis = Coords.ZAxis.UnsafeNormal();
        } else if (AttachFlipZ) {
            Coords.ZAxis.X = 1.0f;
        } else {
            Coords.ZAxis.Z = 1.0f;
        }
        if (Attachment.TargetZ < 0)
            Coords.ZAxis = -Coords.ZAxis;

        if (Abs(Coords.XAxis | Coords.ZAxis) > 0.99f)
            Exchange(Coords.ZAxis.X, Coords.ZAxis.Y);

        if (AttachPreferX) {
            Coords.YAxis = Coords.ZAxis ^ Coords.XAxis;
            Coords.ZAxis = Coords.XAxis ^ Coords.YAxis;
        } else {
            Coords.YAxis = Coords.ZAxis ^ Coords.XAxis;
            Coords.XAxis = Coords.YAxis ^ Coords.ZAxis;
        }
        Level->MoveActor(Actor, Delta, Coords.OrthoRotation(), Hit);
    }
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
FLOAT UseMove(const FVector &Delta, const FRotator &Rotation, UBOOL A, UBOOL B, UBOOL C, UBOOL D,
              UBOOL E);
// FAKEMATCH: the original is ULevel::MoveActor (0x11b780). This body is invented so that the link
// sees that the address of the step is not kept.
__declspec(noinline) UBOOL ULevel::MoveActor(AActor *Actor, const FVector &Delta,
                                             const FRotator &NewRotation, FCheckResult &Hit,
                                             UBOOL bTest, UBOOL bIgnorePawns, UBOOL bIgnoreBases,
                                             UBOOL bNoFail, UBOOL bExtra)
{
    FVector DeltaCopy = Delta;
    FRotator RotationCopy = NewRotation;
    Hit.Time = UseMove(DeltaCopy, RotationCopy, bTest, bIgnorePawns, bIgnoreBases, bNoFail, bExtra);
    Actor->Location = DeltaCopy;
    return Hit.Actor != 0;
}
typedef UBOOL (ULevel::*FMoveActor)(AActor *, const FVector &, const FRotator &, FCheckResult &,
                                    UBOOL, UBOOL, UBOOL, UBOOL, UBOOL);
void EscapeMove(FMoveActor Move);
void Driver_MoveActor() { EscapeMove(&ULevel::MoveActor); }
void Driver_UpdateAttachments(UESoftBody *Body) { Body->UpdateAttachments(); }
