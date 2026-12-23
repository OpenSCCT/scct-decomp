// splayer_mate_layout.h -- what the player controller's search for a team mate to help with
// a climb works with
//
// Member names, types and offsets are those the retail script packages record for each class. Only
// the members the search reads are declared. A virtual function is named only where it is
// identified, otherwise by its slot. The header stands alone: never include unreal_object.h or
// unreal_actor.h beside it.
#ifndef VERSUS_GAME_PLAYER_SPLAYER_MATE_LAYOUT_H
#define VERSUS_GAME_PLAYER_SPLAYER_MATE_LAYOUT_H

#include "../../build.h"
#include "../../../unreal_types.h"
#include "../../core/name.h"
#include "../../object/object.h"
#include "../../math/core_math.h"

extern "C" double __cdecl sqrt(double);
#pragma intrinsic(sqrt)

template<class T> inline T Square(const T A) { return A * A; }

class UFunction;
class ULevel;

// Retail calls this body (0x4f7a0) from functions whose loads around the call show that the
// compiler had it at hand, as for an inline function it chose not to expand.
__declspec(noinline) inline UBOOL FVector::Normalize()
{
    FLOAT SquareSum = X * X + Y * Y + Z * Z;
    if (SquareSum >= 1.e-8f) {
        FLOAT Scale = 1.f / (FLOAT)sqrt(SquareSum);
        X *= Scale;
        Y *= Scale;
        Z *= Scale;
        return 1;
    }
    return 0;
}

// Engine.Actor: 0x2f8 bytes
class AActor : public UObject {
public:
    BYTE     unk_28[0x80 - 0x28];
    FVector  Location;
    BYTE     unk_8c[0xe0 - 0x8c];
    FRotator Rotation;
    BYTE     unk_ec[0x1a4 - 0xec];
    ULevel  *XLevel;
    BYTE     unk_1a8[0x268 - 0x1a8];
    FLOAT    CollisionRadius;
    FLOAT    CollisionHeight;
    BYTE     unk_270[0x2f8 - 0x270];

    ULevel *GetLevel() const { return XLevel; }
};

// Engine.Pawn: 0x4b0 bytes
class APawn : public AActor {
public:
    BYTE unk_2f8[0x4b0 - 0x2f8];
};

class FGeometricElement;

// SBase.SBasePawn: 0xb60 bytes, declared here up to the flags at 0xaf0
class ASBasePawn : public APawn {
public:
    UBOOL CheckIfCanStartSHL(FVector &Start, FVector &Direction, FVector &LedgeStart,
                             FVector &LedgeEnd, UBOOL bThroughPawns);
    BYTE FindHoistClimbType(FGeometricElement *Ledge, FVector Start, FVector Direction,
                            UBOOL bThroughPawns, UBOOL bQuickCheck);
    void eventSendZipPToServer();

    BYTE     unk_4b0[0x574 - 0x4b0];
    FVector  ZipP1;
    FVector  ZipP2;
    BYTE     unk_58c[0xadb - 0x58c];
    BYTE     SPawnType;
    BYTE     unk_adc[0xaf0 - 0xadc];
    BITFIELD bReadyForShortLadder : 1;
    BITFIELD bReadyForHoistClimb : 1;
};

// SBase.SPlayerController: 0xc70 bytes, declared here up to fMaxDistToShortLadder
class ASPlayerController : public AActor {
public:
    BYTE CheckIfCanInteractWithMate(AActor *&MateFound, UBOOL bTestOnly);

    BYTE        unk_2f8[0x2fc - 0x2f8];
    APawn      *Pawn;
    BYTE        unk_300[0x780 - 0x300];
    BYTE        SPawnType;
    BYTE        unk_781[0xb98 - 0x781];
    FLOAT       fMaxDistToShortLadder;
};

// The untyped storage of every dynamic array.
class FArray {
public:
    void *Data;
    INT   ArrayNum;
    INT   ArrayMax;
};

// A dynamic array of T.
template<class T> class TArray : public FArray {
public:
    T &operator()(INT Index) { return ((T *)Data)[Index]; }
    INT Num() const { return ArrayNum; }
};

// The result of a trace against the level.
struct FCheckResult {
    FCheckResult *Next;
    AActor       *Actor;
    FVector       Location;
    FVector       Normal;
    UObject      *Primitive;
    FLOAT         Time;
    INT           Item;
    UObject      *Material;
    INT           unk_30;
    INT           unk_34;

    FCheckResult(FLOAT InTime, FCheckResult *InNext = 0);
};

// Engine.Level
class ULevel : public UObject {
public:
    UBOOL SingleLineCheck(FCheckResult &Hit, AActor *SourceActor, const FVector &End,
                          const FVector &Start, DWORD TraceFlags, const FVector &Extent);

    BYTE             unk_28[0x5c - 0x28];
    TArray<AActor *> Actors;
};

typedef char OffsetOfFlags[sizeof(ASBasePawn) == 0xaf4 ? 1 : -1];
typedef char OffsetOfDistance[sizeof(ASPlayerController) == 0xb9c ? 1 : -1];

#endif // VERSUS_SPLAYER_MATE_LAYOUT_H
