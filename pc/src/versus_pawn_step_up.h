// versus_pawn_step_up.h -- what APawn::stepUp and its callees read (Versus)
//
// Member names and offsets come from the script class index; the names of the virtual slots come
// from their recorded AActor bodies.
#ifndef VERSUS_PAWN_STEP_UP_H
#define VERSUS_PAWN_STEP_UP_H

typedef unsigned char BYTE;
typedef int INT;
typedef unsigned long DWORD;
typedef DWORD UBOOL;
typedef float FLOAT;

extern "C" double __cdecl sqrt(double);
#pragma intrinsic(sqrt)
extern "C" double __cdecl fabs(double);
#pragma intrinsic(fabs)

inline FLOAT Abs(FLOAT Value) { return (FLOAT)fabs(Value); }

struct FVector {
    FLOAT X, Y, Z;

    FVector() {}
    FVector(const FVector &V) : X(V.X), Y(V.Y), Z(V.Z) {}
    FVector(FLOAT InX, FLOAT InY, FLOAT InZ) : X(InX), Y(InY), Z(InZ) {}
    FLOAT operator|(const FVector &V) const { return X * V.X + Y * V.Y + Z * V.Z; }
    FVector operator^(const FVector &V) const
    {
        return FVector(Y * V.Z - Z * V.Y, Z * V.X - X * V.Z, X * V.Y - Y * V.X);
    }
    FVector operator-() const { return FVector(-X, -Y, -Z); }
    FVector operator-(const FVector &V) const { return FVector(X - V.X, Y - V.Y, Z - V.Z); }
    FVector operator*(FLOAT Scale) const { return FVector(X * Scale, Y * Scale, Z * Scale); }
    FVector operator*=(FLOAT Scale)
    {
        X *= Scale;
        Y *= Scale;
        Z *= Scale;
        return *this;
    }
    FLOAT Size() const { return (FLOAT)sqrt(X * X + Y * Y + Z * Z); }
    FLOAT SizeSquared() const { return X * X + Y * Y + Z * Z; }
    FVector SafeNormal() const;
};

inline FVector operator*(FLOAT Scale, const FVector &V) { return V.operator*(Scale); }

extern const FVector &GMath_Zero;

struct FRotator {
    INT Pitch, Yaw, Roll;
};

enum EPhysics { PHYS_Walking = 1, PHYS_Falling = 2 };

class AActor;
class UClass;
class ULevel;
class UMaterial;
class UPrimitive;

class UObject {
public:
    virtual ~UObject();

    BYTE    unk_4[0x24 - 0x4];
    UClass *Class;                          // +0x24
};

class UClass : public UObject {
public:
    UClass *SuperField;                     // +0x28
};

// True if Object is of class SomeBase or of one derived from it. The name is ours.
__forceinline UBOOL IsA(const UObject *Object, UClass *SomeBase)
{
    for (UClass *Test = Object->Class; Test; Test = Test->SuperField)
        if (Test == SomeBase)
            return 1;
    return SomeBase == 0;
}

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
};

class AActor : public UObject {
public:
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5();
    virtual void VirtualSlot6();
    virtual void VirtualSlot7();
    virtual void VirtualSlot8();
    virtual void VirtualSlot9();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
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
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();
    virtual void VirtualSlot62();
    virtual void VirtualSlot63();
    virtual void VirtualSlot64();
    virtual void VirtualSlot65();
    virtual void processHitWall(const FVector &HitNormal, AActor *HitActor);    // slot 66
    virtual void VirtualSlot67();
    virtual void VirtualSlot68();
    virtual void VirtualSlot69();
    virtual void VirtualSlot70();
    virtual void stepUp(const FVector &GravDir, const FVector &DesiredDir,
                        FVector Delta, FCheckResult &Hit);                      // slot 71

    BYTE     unk_28[0x8c - 0x28];
    FVector  Velocity;                      // +0x8c
    BYTE     unk_98[0xe0 - 0x98];
    FRotator Rotation;                      // +0xe0
    BYTE     unk_ec[0x1a4 - 0xec];
    ULevel  *XLevel;                        // +0x1a4
    BYTE     unk_1a8[0x27c - 0x1a8];
    FLOAT    Mass;                          // +0x27c
    BYTE     unk_280[0x2d8 - 0x280];
    BYTE     Physics;                       // +0x2d8
    BYTE     unk_2d9[0x2f4 - 0x2d9];
    DWORD    unk_2f4_0 : 16;                // +0x2f4
    DWORD    bIsAPlayerController : 1;

    ULevel *GetLevel() const { return XLevel; }
    void TwoWallAdjust(const FVector &DesiredDir, FVector &Delta, const FVector &HitNormal,
                       const FVector &OldHitNormal, FLOAT HitTime);
};

class APawn : public AActor {
public:
    BYTE     unk_2f8[0x38c - 0x2f8];
    AActor  *Controller;                    // +0x38c
    BYTE     unk_390[0x4a8 - 0x390];
    DWORD    unk_4a8_0 : 22;                // +0x4a8
    DWORD    bNoVelocityUpdate : 1;

    virtual void stepUp(const FVector &GravDir, const FVector &DesiredDir,
                        FVector Delta, FCheckResult &Hit);
};

class ADecoration : public AActor {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    BYTE     unk_2f8[0x2fc - 0x2f8];
    DWORD    bPushable : 1;                 // +0x2fc
};

class ULevel : public UObject {
public:
    UBOOL MoveActor(AActor *Actor, const FVector &Delta, const FRotator &NewRotation,
                    FCheckResult &Hit, UBOOL bTest = 0, UBOOL bIgnorePawns = 0,
                    UBOOL bIgnoreBases = 0, UBOOL bNoFail = 0, UBOOL bUnused = 0);
};

#endif
