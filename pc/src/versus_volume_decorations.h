// versus_volume_decorations.h -- what the decorations of a volume need
#ifndef VERSUS_VOLUME_DECORATIONS_H
#define VERSUS_VOLUME_DECORATIONS_H

#include "versus_array_storage.h"

#define MAXWORD 0xffff

struct FRotator {
    INT Pitch, Yaw, Roll;

    FRotator() {}
    FRotator(INT InPitch, INT InYaw, INT InRoll) : Pitch(InPitch), Yaw(InYaw), Roll(InRoll) {}
};

struct FVector {
    FLOAT X, Y, Z;

    FVector() {}
    FVector(const FVector &V) : X(V.X), Y(V.Y), Z(V.Z) {}
    FVector(FLOAT InX, FLOAT InY, FLOAT InZ) : X(InX), Y(InY), Z(InZ) {}
    FVector operator+(const FVector &V) const { return FVector(X + V.X, Y + V.Y, Z + V.Z); }
    FVector operator-(const FVector &V) const { return FVector(X - V.X, Y - V.Y, Z - V.Z); }
    FVector operator*(FLOAT Scale) const { return FVector(X * Scale, Y * Scale, Z * Scale); }
    UBOOL IsZero() const { return X == 0.f && Y == 0.f && Z == 0.f; }
    FRotator Rotation();                                    // 0x500c0
};

struct FPlane : public FVector {
    FLOAT W;

    FPlane() {}
    FPlane(const FVector &V, FLOAT InW) : FVector(V), W(InW) {}
    FPlane(FLOAT InX, FLOAT InY, FLOAT InZ, FLOAT InW) : FVector(InX, InY, InZ), W(InW) {}
};

struct FMatrix {
    FLOAT M[4][4];

    FMatrix() {}
    FPlane TransformFPlane(const FPlane &P) const;          // 0x4fe60
    FVector TransformFVector(const FVector &V) const;       // 0x4ff40
    // FAKEMATCH: the original is TransformFVector, expanded at this call and called at others
    FVector TransformPoint(const FVector &V) const
    {
        return TransformFPlane(FPlane(V.X, V.Y, V.Z, 1.f));
    }
};

extern "C" __declspec(dllimport) int __cdecl rand(void);
extern const FLOAT InvRandMax;
inline FLOAT appFrand() { return rand() * InvRandMax; }

template <class T> inline T Min(const T A, const T B) { return (A <= B) ? A : B; }
template <class T> inline T Max(const T A, const T B) { return (A >= B) ? A : B; }

struct FName {
    INT Index;

    FName() {}
    FName(INT N) : Index(N) {}
};

template <class T> class TArray : public FArray {
public:
    T &operator()(INT Index) { return ((T *)Data)[Index]; }
    INT Num() const { return ArrayNum; }
};

struct FBox {
    FVector Min, Max;

    FBox() {}
    FBox(const FVector &InMin, const FVector &InMax);       // 0x81ad0
    FVector GetExtent() const;                              // 0x9e0f0
};

struct FRange {
    FLOAT Min, Max;

    FRange() {}
    FRange(FLOAT A, FLOAT B) : Min(::Min(A, B)), Max(::Max(A, B)) {}
    FLOAT GetRand() const { return Max + (Min - Max) * appFrand(); }
    UBOOL IsZero() const { return Min == 0.f && Max == 0.f; }
};

class UObject;
class UClass;
class AActor;
class APawn;
class ULevel;

class UStruct {
public:
    BYTE     unk_00[0x28];
    UStruct *SuperField;                // 0x28
};

class UClass : public UStruct {};

class UObject {
public:
    UBOOL IsA(const UClass *SomeBase) const
    {
        for (const UStruct *C = Class; C; C = C->SuperField)
            if (C == (const UStruct *)SomeBase)
                return 1;
        return 0;
    }

    void  *VTable;
    BYTE   unk_04[0x24 - 4];
    UClass *Class;                      // 0x24
};

template <class T> inline T *Cast(UObject *Source)
{
    return Source && Source->IsA(&T::PrivateStaticClass) ? (T *)Source : 0;
}

struct FCheckResult;

// What has a shape. Only the slots used here have names.
class UPrimitive {
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void Virtual10();
    virtual void Virtual11();
    virtual void Virtual12();
    virtual void Virtual13();
    virtual void Virtual14();
    virtual void Virtual15();
    virtual void Virtual16();
    virtual void Virtual17();
    virtual void Virtual18();
    virtual void Virtual19();
    virtual void Virtual20();
    virtual void Virtual21();
    virtual UBOOL PointCheck(FCheckResult &Result, AActor *Owner, const FVector &Location,
                             const FVector &Extent, DWORD ExtraNodeFlags);
    virtual void Virtual23();
    virtual FBox GetRenderBoundingBox(const AActor *Owner);
    virtual FPlane GetRenderBoundingSphere(const AActor *Owner);
};
class UStaticMesh : public UPrimitive {};
class UModel : public UPrimitive {};

class FCollisionOctreeA {
public:
    void AddActor(AActor *Actor);
    void __stdcall RemoveActor(AActor *Actor);
};

// Engine.Actor. The member names are the script class's.
class AActor : public UObject {
public:
    FMatrix &LocalToWorld(FMatrix &Result) const;           // 0x9e5b0
    void SetDrawScale(FLOAT NewScale);                      // 0x90370

    ULevel *GetLevel() const { return XLevel; }

    BYTE         unk_28[0x80 - 0x28];
    FVector      Location;              // 0x80
    BYTE         unk_8c[0xe0 - 0x8c];
    FRotator     Rotation;              // 0xe0
    BYTE         unk_ec[0x100 - 0xec];
    UStaticMesh *StaticMesh;            // 0x100
    BYTE         unk_104[0x1a4 - 0x104];
    ULevel      *XLevel;                // 0x1a4
    BYTE         unk_1a8[0x238 - 0x1a8];
    UModel      *Brush;                 // 0x238
    FLOAT        DrawScale;             // 0x23c
    BYTE         unk_240[0x268 - 0x240];
    FLOAT        CollisionRadius;       // 0x268
    FLOAT        CollisionHeight;       // 0x26c
    BYTE         unk_270[0x2d9 - 0x270];
    BYTE         DrawType;              // 0x2d9
    BYTE         unk_2da[0x2ec - 0x2da];
    DWORD        unk_2ec;               // 0x2ec
    DWORD        unk_2f0;               // 0x2f0
    BYTE         unk_2f4[4];
};

class ADecoVolumeObject : public AActor {
public:
    static UClass PrivateStaticClass;
};

// The first arrays of a level, and its geometry.
class ULevel : public UObject {
public:
    AActor *SpawnActor(UClass *Class, FName InName, const FVector &Location,
                       const FRotator &Rotation, AActor *Template, UBOOL bNoCollisionFail,
                       UBOOL bRemoteOwned, AActor *Owner, APawn *Instigator);   // 0x11a3d0
    UBOOL __stdcall DestroyActor(AActor *Actor, UBOOL bNetForce);               // 0x11a790
    UBOOL FarMoveActor(AActor *Actor, const FVector &DestLocation, UBOOL bTest,
                       UBOOL bNoCheck, UBOOL bAttachedMove);                    // 0x11b4b0
    UBOOL SingleLineCheck(FCheckResult &Hit, AActor *SourceActor, const FVector &End,
                          const FVector &Start, DWORD TraceFlags,
                          const FVector &Extent);                               // 0x11d200
    UBOOL DropToFloor(AActor *Actor, INT bAlign, AActor *Volume);               // 0xf74a0
    AActor *GetLevelInfo() { return Actors(0); }

    BYTE             unk_28[0x2c - 0x28];
    TArray<AActor *> Actors;            // 0x2c
    BYTE             unk_38[0x13c - 0x38];
    UModel          *Model;             // 0x13c
    BYTE             unk_140[0x3a48 - 0x140];
    FCollisionOctreeA  *Hash;              // 0x3a48
};

#endif
