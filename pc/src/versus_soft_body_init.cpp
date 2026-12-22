// versus_soft_body_init.cpp -- setting a soft body up from the actor that owns it
#include "versus_build.h"
#include "unreal_object.h"

class FMalloc {
public:
    virtual void *Malloc(DWORD Count, const TCHAR *Tag) = 0;
    virtual void *Realloc(void *Original, DWORD Count, const TCHAR *Tag) = 0;
    virtual void Free(void *Original) = 0;
};
extern FMalloc *GMalloc;

inline FLOAT Clamp(FLOAT Value, FLOAT Low, FLOAT High)
{
    return Value < Low ? Low : Value < High ? Value : High;
}
template<class T> inline T Min(const T A, const T B) { return A <= B ? A : B; }
template<class T> inline T Max(const T A, const T B) { return A >= B ? A : B; }

extern "C" double __cdecl sqrt(double);
#pragma intrinsic(sqrt)
inline FLOAT appSqrt(FLOAT Value) { return (FLOAT)sqrt(Value); }

struct FVector {
    FLOAT X;
    FLOAT Y;
    FLOAT Z;

    FVector() {}
    FVector(FLOAT InX, FLOAT InY, FLOAT InZ) : X(InX), Y(InY), Z(InZ) {}
    UBOOL operator==(const FVector &V) const { return X == V.X && Y == V.Y && Z == V.Z; }
    FLOAT SizeSquared() const { return X * X + Y * Y + Z * Z; }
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
    FPlane(const FVector &Normal, FLOAT InW) : FVector(Normal), W(InW) {}
    UBOOL operator==(const FPlane &P) const
    {
        return X == P.X && Y == P.Y && Z == P.Z && W == P.W;
    }
};

extern const FVector &GMath_UnitX;
extern const FVector &GMath_Zero;

// A box between two corners. An empty box has the unit vector X for its lower corner and zero for
// its upper one, which no real box can have.
struct FBox {
    FVector Min;
    FVector Max;

    FBox() : Min(GMath_UnitX), Max(GMath_Zero) {}
    FBox(const FVector &InMin, const FVector &InMax) : Min(GMath_UnitX), Max(GMath_Zero)
    {
        *this += InMin;
        *this += InMax;
    }
    UBOOL IsValid() const { return Min.X - Max.X != 1.0f; }
    UBOOL operator==(const FBox &Box) const { return Min == Box.Min && Max == Box.Max; }
    FBox &operator+=(const FVector &Other);
};

struct FESBSegment {
    FBox Box;
    FESBSegment(const FBox &InBox) : Box(InBox) {}
    UBOOL operator==(const FESBSegment &S) const { return Box == S.Box; }
};

struct FRange {
    FLOAT Min;
    FLOAT Max;
};

struct FRangeVector {
    FRange X;
    FRange Y;
    FRange Z;
};

class FArray {
public:
    void *Data;
    INT ArrayNum;
    INT ArrayMax;

    void Realloc(INT ElementSize)
    {
        if (Data == 0)
            Data = GMalloc->Malloc(ArrayMax * ElementSize, L"FArray::Add");
        else
            Data = GMalloc->Realloc(Data, ArrayMax * ElementSize, L"FArray");
    }
    INT Add(INT Count, INT ElementSize)
    {
        INT Index = ArrayNum;
        if ((ArrayNum += Count) > ArrayMax) {
            ArrayMax = ArrayNum + 3 * ArrayNum / 8 + 32;
            Realloc(ElementSize);
        }
        return Index;
    }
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

template<class T> class TArray : public FArray {
public:
    INT Num() const { return ArrayNum; }
    T &operator()(INT Index) { return ((T *)Data)[Index]; }
    INT AddItem(const T &Item)
    {
        INT Index = Add(1, sizeof(T));
        (*this)(Index) = Item;
        return Index;
    }
    __declspec(noinline) INT AddUniqueItem(const T &Item)
    {
        for (INT Index = 0; Index < ArrayNum; Index++)
            if ((*this)(Index) == Item)
                return Index;
        return AddItem(Item);
    }
};

class AActor : public UObject {
public:
    BYTE unk_28[0x2e8 - 0x28];
    DWORD unk_2e8_0 : 11;
    DWORD bStatic : 1;
    BYTE unk_2ec[0x2f8 - 0x2ec];
};

// An actor the designer hung on the body: the particle it hangs on and the two it lines up with.
struct FSBAttachment {
    AActor *AttachedActor;
    INT Hook;
    INT TargetX;
    INT TargetZ;
};

class AESoftBodyActor : public AActor {
public:
    class UESoftBody *SoftBody;
    TArray<FSBAttachment> Attach;
    TArray<FPlane> collPlanes;
    TArray<FRangeVector> collBoxes;
    TArray<FPlane> collSpheres;
    FVector Gravity;
    FVector windMin;
    FVector windMax;
    FLOAT windUScale;
    FLOAT windVScale;
    FLOAT windUPan;
    FLOAT windVPan;
    FLOAT friction;
    INT nbIter;
    INT nbNormalizeIter;
    DWORD collActor : 1;
    FLOAT EnergyFactor;
    FLOAT hitDamping;
    FLOAT dragForce;
    FLOAT fLastSoundTime;
    INT BulletHitFactor;
    DWORD attachPreferX : 1;
    DWORD attachFlipZ : 1;
    DWORD spotsLitBothSides : 1;
    class USound *shotSound;
    class USound *collSound;
    DWORD pillsTest : 1;
};

class UESoftBody : public UObject {
public:
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void InitFromOwner();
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
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void Attach(AActor *Actor, INT Hook, INT TargetX, INT TargetZ);

    BYTE unk_28[0x54 - 0x28];
    AESoftBodyActor *Owner;
    BYTE unk_58[0x88 - 0x58];
    TArray<FSBAttachment> Attachments;
    TArray<FPlane> CollisionPlanes;
    TArray<FESBSegment> CollisionBoxes;
    TArray<FPlane> CollisionSpheres;
    FVector Gravity;
    FVector WindMin;
    FVector WindMax;
    FLOAT WindUScale;
    FLOAT WindVScale;
    FLOAT WindUPan;
    FLOAT WindVPan;
    UBOOL CollideActors;
    UBOOL AttachPreferX;
    UBOOL AttachFlipZ;
    UBOOL PillsTest;
    FLOAT Friction;
    INT NumIterations;
    INT NumNormalizeIterations;
    BYTE unk_108[0x110 - 0x108];
    FLOAT EnergyFactor;
    BYTE unk_114[0x134 - 0x114];
    FLOAT HitDamping;
    FLOAT DragForce;
    BYTE unk_13c[0x154 - 0x13c];
    INT BulletHitFactor;
    UBOOL SpotsLitBothSides;
};

// UESoftBody::InitFromOwner
void UESoftBody::InitFromOwner()
{
    Gravity = Owner->Gravity;
    WindMin = Owner->windMin;
    WindMax = Owner->windMax;
    WindUScale = Owner->windUScale;
    WindVScale = Owner->windVScale;
    WindUPan = Owner->windUPan;
    WindVPan = Owner->windVPan;
    CollideActors = Owner->collActor;
    PillsTest = Owner->pillsTest;
    Friction = Clamp(Owner->friction, 0.0f, 1.0f);
    NumIterations = Owner->nbIter;
    NumNormalizeIterations = Owner->nbNormalizeIter;
    AttachPreferX = Owner->attachPreferX;
    AttachFlipZ = Owner->attachFlipZ;
    DragForce = Clamp(Owner->dragForce, 0.0f, 10000.0f);
    HitDamping = Clamp(Owner->hitDamping, 0.0f, 1.0f);
    EnergyFactor = Owner->EnergyFactor;
    BulletHitFactor = Owner->BulletHitFactor;
    SpotsLitBothSides = Owner->spotsLitBothSides;

    CollisionPlanes.Empty();
    CollisionBoxes.Empty();
    CollisionSpheres.Empty();
    Attachments.Empty();

    for (INT i = 0; i < Owner->collPlanes.Num(); i++) {
        if (Owner->collPlanes(i).SizeSquared() > 0.0f) {
            FVector Normal = Owner->collPlanes(i).UnsafeNormal();
            FPlane Plane;
            Plane = FPlane(Normal.X, Normal.Y, Normal.Z, Owner->collPlanes(i).W);
            CollisionPlanes.AddUniqueItem(Plane);
        }
    }
    for (INT i = 0; i < Owner->collBoxes.Num(); i++) {
        const FRangeVector &Range = Owner->collBoxes(i);
        if (Range.X.Min <= Range.X.Max && Range.Y.Min <= Range.Y.Max
            && Range.Z.Min <= Range.Z.Max) {
            CollisionBoxes.AddUniqueItem(FBox(
                FVector(Owner->collBoxes(i).X.Min, Owner->collBoxes(i).Y.Min,
                        Owner->collBoxes(i).Z.Min),
                FVector(Owner->collBoxes(i).X.Max, Owner->collBoxes(i).Y.Max,
                        Owner->collBoxes(i).Z.Max)));
        }
    }
    for (INT i = 0; i < Owner->collSpheres.Num(); i++) {
        if (Owner->collSpheres(i).W > 0.0f)
            CollisionSpheres.AddUniqueItem(FPlane(Owner->collSpheres(i)));
    }
    for (INT i = 0; i < Owner->Attach.Num(); i++) {
        FSBAttachment &A = Owner->Attach(i);
        if (A.AttachedActor && !A.AttachedActor->bStatic)
            Attach(A.AttachedActor, A.Hook, A.TargetX, A.TargetZ);
    }
}

// Scaffolding for the link, not part of the unit: FBox::operator+= is recorded on its own.
__declspec(noinline) FBox &FBox::operator+=(const FVector &Other)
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
void Escape(void *);
void Driver_InitFromOwner(UESoftBody *Body)
{
    Escape(&GMalloc);
    Body->InitFromOwner();
}
