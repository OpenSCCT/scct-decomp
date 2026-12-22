// versus_actor_turning.h -- what AActor::physicsRotation and its callees read (Versus)
//
// Member names and offsets come from the script class index.
#ifndef VERSUS_ACTOR_TURNING_H
#define VERSUS_ACTOR_TURNING_H

typedef unsigned char BYTE;
typedef int INT;
typedef unsigned long DWORD;
typedef DWORD UBOOL;
typedef float FLOAT;

struct FVector {
    FLOAT X, Y, Z;
};

extern const FVector &GMath_Zero;

struct FRotator {
    INT Pitch, Yaw, Roll;

    FRotator() {}
    FRotator(INT InPitch, INT InYaw, INT InRoll) : Pitch(InPitch), Yaw(InYaw), Roll(InRoll) {}
    UBOOL operator==(const FRotator &R) const
    {
        return Pitch == R.Pitch && Yaw == R.Yaw && Roll == R.Roll;
    }
    UBOOL operator!=(const FRotator &R) const
    {
        return Pitch != R.Pitch || Yaw != R.Yaw || Roll != R.Roll;
    }
};

inline INT appTrunc(FLOAT Value) { return (INT)Value; }

enum EName { NAME_PROBEMIN = 0x12c, NAME_EndedRotation = 0x145, NAME_PROBEMAX = 0x16c };

struct FName {
    INT Index;

    FName(EName N) : Index(N) {}
};

struct FStateFrame {
    BYTE unk_0[0x18];
    unsigned __int64 ProbeMask;             // +0x18
};

class UFunction;
class UPrimitive;
class UMaterial;
class ULevel;

class UObject {
public:
    virtual ~UObject();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void ProcessEvent(UFunction *Function, void *Parms, void *Result = 0);

    BYTE         unk_4[0xc - 0x4];
    FStateFrame *StateFrame;                // +0x0c, set while the object runs state code
    BYTE         unk_10[0x28 - 0x10];

    UFunction *FindFunctionChecked(FName InName, UBOOL Global = 0);
    UBOOL IsProbing(FName ProbeName) const;
};

class AActor : public UObject {
public:
    BYTE     unk_28[0xe0 - 0x28];
    FRotator Rotation;                      // +0xe0
    BYTE     unk_ec[0x1a4 - 0xec];
    ULevel  *XLevel;                        // +0x1a4
    BYTE     unk_1a8[0x280 - 0x1a8];
    FRotator RotationRate;                  // +0x280
    FRotator DesiredRotation;               // +0x28c
    BYTE     unk_298[0x2f0 - 0x298];
    DWORD    unk_2f0_0 : 27;                // +0x2f0
    DWORD    bFixedRotationDir : 1;
    DWORD    bRotateToDesired : 1;

    ULevel *GetLevel() const { return XLevel; }

    INT fixedTurn(INT Current, INT Desired, INT DeltaRate);
    void physicsRotation(FLOAT DeltaTime);
    void eventEndedRotation();
};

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

class ULevel : public UObject {
public:
    UBOOL MoveActor(AActor *Actor, const FVector &Delta, const FRotator &NewRotation,
                    FCheckResult &Hit, UBOOL bTest = 0, UBOOL bIgnorePawns = 0,
                    UBOOL bIgnoreBases = 0, UBOOL bNoFail = 0, UBOOL bUnused = 0);
};

#endif
