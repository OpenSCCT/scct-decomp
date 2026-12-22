// versus_pawn_physics_rotation.h -- what APawn::physicsRotation and its callees read (Versus)
//
// Member names and offsets come from the script class index.
#ifndef VERSUS_PAWN_PHYSICS_ROTATION_H
#define VERSUS_PAWN_PHYSICS_ROTATION_H

typedef unsigned char BYTE;
typedef int INT;
typedef unsigned long DWORD;
typedef DWORD UBOOL;
typedef float FLOAT;

extern "C" __declspec(dllimport) double __cdecl floor(double);

inline INT appTrunc(FLOAT Value) { return (INT)Value; }
inline INT appFloor(FLOAT Value) { return appTrunc(floor(Value)); }
INT appRound(FLOAT Value);

template <class T> inline T Abs(const T A) { return (A >= (T)0) ? A : -A; }
template <class T> inline T Min(const T A, const T B) { return (A <= B) ? A : B; }
template <class T> inline T Max(const T A, const T B) { return (A >= B) ? A : B; }
template <class T> inline T Clamp(const T X, const T Low, const T High)
{
    return X < Low ? Low : X < High ? X : High;
}

struct FCoords;

struct FVector {
    FLOAT X, Y, Z;

    FVector() {}
    FVector(FLOAT InX, FLOAT InY, FLOAT InZ) : X(InX), Y(InY), Z(InZ) {}
    FVector operator-(const FVector &V) const { return FVector(X - V.X, Y - V.Y, Z - V.Z); }
    FVector operator/(FLOAT Scale) const
    {
        FLOAT RScale = 1.f / Scale;
        return FVector(X * RScale, Y * RScale, Z * RScale);
    }
    FLOAT operator|(const FVector &V) const { return X * V.X + Y * V.Y + Z * V.Z; }
    // Out of line, as retail calls it (0x40780).
    __declspec(noinline) FLOAT SizeSquared() const { return X * X + Y * Y + Z * Z; }
    FVector TransformVectorBy(const FCoords &Coords) const;
};

extern const FVector &GMath_Zero;

struct FRotator {
    INT Pitch, Yaw, Roll;

    UBOOL operator!=(const FRotator &R) const
    {
        return Pitch != R.Pitch || Yaw != R.Yaw || Roll != R.Roll;
    }
};

struct FCoords {
    FVector Origin;
    FVector XAxis;
    FVector YAxis;
    FVector ZAxis;

    FCoords operator/(const FRotator &Rot) const;
};

struct FGlobalMath {
    FCoords UnitCoords;
};

extern FGlobalMath GMath;

enum EPhysics {
    PHYS_Walking = 1,
    PHYS_Falling = 2,
    PHYS_RootMotion = 5,
    PHYS_FollowParent = 12,
};

class AActor;
class AController;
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
inline UBOOL IsA(const UObject *Object, UClass *SomeBase)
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

    FCheckResult(FLOAT InTime, FCheckResult *InNext = 0);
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
    virtual void VirtualSlot66();
    virtual void VirtualSlot67();
    virtual void VirtualSlot68();
    virtual FRotator FindSlopeRotation(const FVector &FloorNormal, FRotator &NewRotation);

    BYTE     unk_28[0x8c - 0x28];
    FVector  Velocity;                      // +0x8c
    BYTE     unk_98[0xe0 - 0x98];
    FRotator Rotation;                      // +0xe0
    BYTE     unk_ec[0x1a4 - 0xec];
    ULevel  *XLevel;                        // +0x1a4
    BYTE     unk_1a8[0x280 - 0x1a8];
    FRotator RotationRate;                  // +0x280
    FRotator DesiredRotation;               // +0x28c
    BYTE     unk_298[0x2d8 - 0x298];
    BYTE     Physics;                       // +0x2d8
    BYTE     unk_2d9[0x2f0 - 0x2d9];
    DWORD    unk_2f0_0 : 27;                // +0x2f0
    DWORD    bFixedRotationDir : 1;
    DWORD    bRotateToDesired : 1;
    DWORD    unk_2f0_29 : 3;
    DWORD    unk_2f4_0 : 16;                // +0x2f4
    DWORD    bIsAPlayerController : 1;

    ULevel *GetLevel() const { return XLevel; }
    INT fixedTurn(INT Current, INT Desired, INT DeltaRate);
};

class APawn : public AActor {
public:
    BYTE         unk_2f8[0x304 - 0x2f8];
    FVector      Floor;                     // +0x304
    BYTE         unk_310[0x38c - 0x310];
    AController *Controller;                // +0x38c
    BYTE         unk_390[0x3d8 - 0x390];
    FLOAT        AccelRate;                 // +0x3d8
    BYTE         unk_3dc[0x4a2 - 0x3dc];
    BYTE         Visibility;                // +0x4a2
    BYTE         unk_4a3[0x4a8 - 0x4a3];
    DWORD        unk_4a8_0 : 8;             // +0x4a8
    DWORD        bCrawler : 1;
    DWORD        unk_4a8_9 : 23;
    DWORD        unk_4ac_0 : 9;             // +0x4ac
    DWORD        bRollToDesired : 1;

    virtual void physicsRotation(FLOAT DeltaTime, const FVector &OldVelocity);
};

class AController : public AActor {
public:
    BYTE     unk_2f8[0x310 - 0x2f8];
    DWORD    unk_310_0 : 12;                // +0x310
    DWORD    bEnemyAcquired : 1;
    BYTE     unk_314[0x340 - 0x314];
    AActor  *Focus;                         // +0x340
    BYTE     unk_344[0x34c - 0x344];
    INT      AcquisitionYawRate;            // +0x34c
    APawn   *Enemy;                         // +0x350
};

class APlayerController : public AController {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    BYTE     unk_354[0x5a8 - 0x354];
    INT      unk_5a8;                       // +0x5a8, a turn rate
};

template <class T> inline T *Cast(UObject *Object)
{
    return Object && IsA(Object, T::StaticClass()) ? (T *)Object : 0;
}

class ULevel : public UObject {
public:
    UBOOL MoveActor(AActor *Actor, const FVector &Delta, const FRotator &NewRotation,
                    FCheckResult &Hit, UBOOL bTest = 0, UBOOL bIgnorePawns = 0,
                    UBOOL bIgnoreBases = 0, UBOOL bNoFail = 0, UBOOL bUnused = 0);
};

#endif
