// versus_splayercontroller_free_move.cpp -- a new saved move of the player controller
//
// Member names and offsets are those the script packages record for each class; only the members
// used here are laid out.
#include "versus_build.h"
#include "unreal_types.h"

class UClass;
class ULevel;
class APawn;

enum EName { NAME_None = 0 };

// An index into the global name table. ULevel::SpawnActor was compiled with it declared a
// structure.
struct FName {
    INT Index;

    FName(EName N) : Index(N) {}
};

struct FVector {
    FLOAT X, Y, Z;
};

// Angles in units of 1/65536 of a turn.
struct FRotator {
    INT Pitch, Yaw, Roll;

    FRotator(INT InPitch, INT InYaw, INT InRoll) : Pitch(InPitch), Yaw(InYaw), Roll(InRoll) {}
};

extern const FVector &GMath_Zero;      // the zero vector

// Engine.Actor
class AActor {
public:
    ULevel *GetLevel() const { return XLevel; }

    BYTE    unk_0[0x1a4];
    ULevel *XLevel;
    BYTE    unk_1a8[0x2f8 - 0x1a8];
};

class ULevel {
public:
    AActor *SpawnActor(UClass *Class, FName InName, const FVector &Location,
                       const FRotator &Rotation, AActor *Template, UBOOL bNoCollisionFail,
                       UBOOL bRemoteOwned, AActor *Owner, APawn *Instigator);
};

// SBase.SSavedMove
class ASSavedMove : public AActor {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    ASSavedMove *NextMove;
};

// SBase.SPlayerController
class ASPlayerController : public AActor {
public:
    ASSavedMove *GetFreeMove();

    BYTE         unk_2f8[0x60c - 0x2f8];
    ASSavedMove *FirstSMove;
};

// ASPlayerController::GetFreeMove: spawns a saved move and starts the player's list with
// it if the list is empty. Gives back the first of the list when a hundred are waiting. Name
// invented.
ASSavedMove *ASPlayerController::GetFreeMove()
{
    if (FirstSMove) {
        INT Count = 0;
        for (ASSavedMove *Move = FirstSMove; Move; Move = Move->NextMove)
            Count++;
        if (Count > 99)
            return FirstSMove;
        return (ASSavedMove *)GetLevel()->SpawnActor(ASSavedMove::StaticClass(), NAME_None,
                                                     GMath_Zero, FRotator(0, 0, 0), 0, 0, 0, 0,
                                                     0);
    }
    FirstSMove = (ASSavedMove *)GetLevel()->SpawnActor(ASSavedMove::StaticClass(), NAME_None,
                                                       GMath_Zero, FRotator(0, 0, 0), 0, 0, 0, 0,
                                                       0);
    return FirstSMove;
}
