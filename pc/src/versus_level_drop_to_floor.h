// versus_level_drop_to_floor.h -- the types ULevel::DropToFloor uses
//
// Those of versus_deco_types.h, with a copy constructor for FVector and the check result.
#ifndef VERSUS_LEVEL_DROP_TO_FLOOR_H
#define VERSUS_LEVEL_DROP_TO_FLOOR_H

#include "versus_array_storage.h"

#define MAXWORD 0xffff

// An assertion, compiled out (inferred, no text of one survives). It leaves no code, but the way out counts when the link decides
// which inline functions to expand after it.
__declspec(noreturn) void appFailAssert(const char *Expr, const char *File, INT Line);
#define check(e) { if (0) appFailAssert(#e, "", 0); }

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

template <class T> class TArray : public FArray {
public:
    T &operator()(INT Index) { return ((T *)Data)[Index]; }
    INT Num() const { return ArrayNum; }
};

struct FBox {
    FVector Min, Max;

    FVector GetExtent() const;                              // 0x9e0f0
};

class UObject;
class UClass;
class AActor;
class APawn;
class ULevel;
struct FCheckResult;

class UObject {
public:
    void *VTable;
    BYTE  unk_04[0x28 - 4];
};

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

// Engine.Actor. The member names are the script class's.
class AActor : public UObject {
public:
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

// The first arrays of a level, and its geometry.
class ULevel : public UObject {
public:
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
};

class UMaterial;

struct FCheckResult {
    FCheckResult *Next;
    AActor       *Actor;
    FVector       Location;
    FVector       Normal;
    UPrimitive   *Primitive;
    FLOAT         Time;
    INT           Item;
    UMaterial    *Material;
    INT           unk_30;
    UBOOL         bNonBlocking;

    FCheckResult(FLOAT InTime, FCheckResult *InNext = 0);
};

#endif
