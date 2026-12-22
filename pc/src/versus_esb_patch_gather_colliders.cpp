// versus_esb_patch_gather_colliders.cpp -- the soft body patch looks for actors that touch it
#include "versus_build.h"
#include "unreal_types.h"

template<class T> inline T Min(const T A, const T B) { return A <= B ? A : B; }
template<class T> inline T Max(const T A, const T B) { return A >= B ? A : B; }

struct FVector {
    FLOAT X, Y, Z;

    FVector() {}
    FVector(FLOAT InX, FLOAT InY, FLOAT InZ) : X(InX), Y(InY), Z(InZ) {}
    FVector(const FVector &V) : X(V.X), Y(V.Y), Z(V.Z) {}
    FVector operator+(const FVector &V) const { return FVector(X + V.X, Y + V.Y, Z + V.Z); }
    FVector operator*(FLOAT Scale) const { return FVector(X * Scale, Y * Scale, Z * Scale); }
};

struct FPlane : public FVector {
    FLOAT W;

    FPlane() {}
    FPlane(const FVector &V, FLOAT InW) : FVector(V), W(InW) {}
    FPlane(FLOAT InX, FLOAT InY, FLOAT InZ, FLOAT InW) : FVector(InX, InY, InZ), W(InW) {}
};

struct FMatrix {
    FMatrix() {}
    FPlane TransformFPlane(const FPlane &P) const;
    FVector TransformPoint(const FVector &V) const
    {
        return TransformFPlane(FPlane(V.X, V.Y, V.Z, 1.0f));
    }
    __declspec(noinline) FVector TransformFVector(const FVector &V) const
    {
        return TransformFPlane(FPlane(V.X, V.Y, V.Z, 1.0f));
    }
    __declspec(noinline) FPlane TransformNormal(const FVector &V) const
    {
        return TransformFPlane(FPlane(V.X, V.Y, V.Z, 0.0f));
    }

    FLOAT M[4][4];
};

struct FRotator {
    INT Pitch, Yaw, Roll;
};

struct FGlobalMath {
    void SinCos(INT Angle, FLOAT *Sine, FLOAT *Cosine);
};
extern FGlobalMath GMath;
extern const FVector &GMath_UnitX;
extern const FVector &GMath_Zero;

// A box between two corners. An empty box has the unit vector X for its lower corner and zero for
// its upper one, which no real box can have.
struct FBox {
    FVector Min;
    FVector Max;

    FBox() : Min(GMath_UnitX), Max(GMath_Zero) {}
    FBox(const FBox &Other) : Min(Other.Min), Max(Other.Max) {}
    const FVector &GetExtrema(INT Index) const { return (&Min)[Index]; }
    UBOOL IsValid() const { return Min.X - Max.X != 1.0f; }
    __declspec(noinline) FBox &Include(const FVector &Other)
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
    __declspec(noinline) FBox TransformBy(const FMatrix &M) const
    {
        FBox NewBox;
        for (INT i = 0; i < 2; i++)
            for (INT j = 0; j < 2; j++)
                for (INT k = 0; k < 2; k++)
                    NewBox.Include(M.TransformPoint(
                        FVector(GetExtrema(i).X, GetExtrema(j).Y, GetExtrema(k).Z)));
        return NewBox;
    }
};

struct FMemStack {
    struct FTaggedMemory;

    void FreeChunks(FTaggedMemory *NewTopChunk);

    BYTE *Top;
    BYTE *End;
    INT DefaultChunkSize;
    FTaggedMemory *TopChunk;
};
extern FMemStack GMem;

// The position of a memory stack at one moment.
class FMemMark {
public:
    FMemMark(FMemStack &InMem) : Mem(&InMem), Top(InMem.Top), SavedChunk(InMem.TopChunk) {}
    void Pop()
    {
        if (SavedChunk != Mem->TopChunk)
            Mem->FreeChunks(SavedChunk);
        Mem->Top = Top;
    }

private:
    FMemStack *Mem;
    BYTE *Top;
    FMemStack::FTaggedMemory *SavedChunk;
};

class AActor;

struct FCheckResult {
    FCheckResult *Next;
    AActor *Actor;
};

class FCollisionOctree {
public:
    FCheckResult *ActorOverlapCheck(FMemStack &Mem, AActor *Actor, FBox *Box, UBOOL bBlockOnly);
};

class ULevel {
public:
    BYTE unk_00[0x3a48];
    FCollisionOctree *Hash;
};

class AActor {
public:
    FMatrix WorldToLocal() const;
    FMatrix &LocalToWorld(FMatrix &Result) const;

    BYTE unk_00[0x80];
    FVector Location;
    FVector Velocity;
    BYTE unk_98[0xb0 - 0x98];
    FVector DrawScale3D;
    FVector PrePivot;
    BYTE unk_c8[0xe0 - 0xc8];
    FRotator Rotation;
    BYTE unk_ec[0x1a4 - 0xec];
    ULevel *XLevel;
    BYTE unk_1a8[0x23c - 0x1a8];
    FLOAT DrawScale;
    BYTE unk_240[0x2f0 - 0x240];
    UBOOL unk_2f0 : 12;
    UBOOL bCollideActors : 1;
    UBOOL bCollideWorld : 1;
    UBOOL bBlockActors : 1;
};

class FArray {
public:
    INT Add(INT Count, INT ElementSize);
    void Empty(INT ElementSize, INT Slack);

    void *Data;
    INT ArrayNum;
    INT ArrayMax;
};

template<class T> class TArray : public FArray {
public:
    T &operator()(INT Index) const { return ((T *)Data)[Index]; }
    INT AddItem(const T &Item);
    TArray &operator=(const TArray &Other);
};

template<class T> inline void *operator new(unsigned int Size, TArray<T> &Array)
{
    INT Index = Array.Add(1, sizeof(T));
    return &Array(Index);
}

// An actor in the way of the patch, in the space of the patch: 0x1c bytes.
struct FESBCollider {
    AActor *Actor;
    FVector Location;
    FVector Velocity;

    FESBCollider(AActor *InActor, const FVector &InLocation, const FVector &InVelocity);
};

class UESBPatch {
public:
    virtual void GatherColliders();
    UBOOL HasEntry(void *Key);

    BYTE unk_04[0x54 - 4];
    AActor *Owner;                  // +0x54
    FBox BoundingBox;               // +0x58
    BYTE unk_70[0xec - 0x70];
    UBOOL bCollideActors;           // +0xec
    BYTE unk_f0[0x11c - 0xf0];
    TArray<FESBCollider> Colliders; // +0x11c
};

// The functions of this group are recorded on their own. Their bodies are here so that the link
// gives the calls below the register conventions of the executable.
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
__declspec(noinline) FESBCollider::FESBCollider(AActor *InActor, const FVector &InLocation,
                                                const FVector &InVelocity)
    : Actor(InActor), Location(InLocation), Velocity(InVelocity)
{
}
template<class T> __declspec(noinline) INT TArray<T>::AddItem(const T &Item)
{
    INT Index = Add(1, sizeof(T));
    (*this)(Index) = Item;
    return Index;
}
template<class T> __declspec(noinline) TArray<T> &TArray<T>::operator=(const TArray &Other)
{
    if (this != &Other) {
        Empty(sizeof(T), Other.ArrayNum);
        for (INT i = 0; i < Other.ArrayNum; i++)
            new(*this) T(Other(i));
    }
    return *this;
}

// UESBPatch::GatherColliders: every blocking actor in the patch's box, where it will be soon.
void UESBPatch::GatherColliders()
{
    if (!Owner->XLevel->Hash || !bCollideActors)
        return;
    FMatrix WorldToPatch = Owner->WorldToLocal();
    FMemMark Mark(GMem);
    FMatrix PatchToWorld;
    FBox Box = BoundingBox.TransformBy(Owner->LocalToWorld(PatchToWorld));
    for (FCheckResult *Hit = Owner->XLevel->Hash->ActorOverlapCheck(GMem, Owner, &Box, 0); Hit;
         Hit = Hit->Next) {
        AActor *Actor = Hit->Actor;
        if (Actor != Owner && Actor->bCollideActors && Actor->bBlockActors) {
            if (!HasEntry(Actor)) {
                Colliders.AddItem(FESBCollider(
                    Hit->Actor,
                    WorldToPatch.TransformFVector(Actor->Location + Actor->Velocity * 0.08f),
                    WorldToPatch.TransformNormal(Actor->Velocity)));
            } else {
                Colliders = Colliders;      // the executable assigns the list to itself
            }
        }
    }
    Mark.Pop();
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void *operator new(unsigned int Size, void *Where) { return Where; }
void Driver_Patch(void *Where)
{
    Escape(new (Where) UESBPatch);
}
