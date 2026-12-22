// versus_pawn_save_state.cpp -- APawn::SaveState
#include "versus_actor_members.h"

// Core.Object.CompressedPosition
struct FCompressedPosition {
    FVector Location;
    FRotator Rotation;
    FVector Velocity;
};

// Engine.Pawn; only the members used here are named.
class APawn : public AActor {
public:
    virtual void SaveState(FActorStateRecord *Record);

    BYTE unk_2f8[0x358 - 0x2f8];
    FCompressedPosition PawnPosition;   // +0x358
    BYTE unk_37c[0x49c - 0x37c];
    FName AnimAction;                   // +0x49c
};

// What an actor saves before the network update; only the members used here are named.
struct FActorStateRecord {
    BYTE unk_0[0x60];
    FName AnimAction;
    FCompressedPosition PawnPosition;
};

// APawn, slot 35: adds the position and the animation to what every actor saves. Its name is invented.
void APawn::SaveState(FActorStateRecord *Record)
{
    Record->PawnPosition = PawnPosition;
    Record->AnimAction = AnimAction;
    AActor::SaveState(Record);
}
