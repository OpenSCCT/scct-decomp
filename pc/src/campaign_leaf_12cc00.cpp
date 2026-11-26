// campaign_leaf_12cc00.cpp -- method at VA 0x10a2cc00: for each 12-byte entry of the array at 0x4c
// whose actor is in a level, moves the actor (ULevel::FarMoveActor) to the height its scale times
// the float at 0xc8 plus its offset gives, when that differs from its height. Its argument is not
// read. The class, member, method and parameter names are invented; AActor, ULevel and
// FarMoveActor are the engine's, and the offsets are the binary's.

#include "campaign_engine_classes.h"

class UnkType_10a2cc00_Entry
{
public:
    AActor* unk_0;
    FLOAT unk_4;
    FLOAT unk_8;
};

class UnkType_10a2cc00
{
public:
    void Unk_10a2cc00(FLOAT DeltaTime);

private:
    char unk_0[0x4c];
    TArray<UnkType_10a2cc00_Entry> unk_4c;
    char unk_58[0xc8 - 0x58];
    FLOAT unk_c8;
};

// UnkType_10a2cc00::Unk_10a2cc00
void UnkType_10a2cc00::Unk_10a2cc00(FLOAT DeltaTime)
{
    INT i;

    for ( i = 0; i < unk_4c.Num(); i++ )
    {
        UnkType_10a2cc00_Entry& Entry = unk_4c(i);
        AActor* Actor = Entry.unk_0;
        ULevel* Level = Actor ? Actor->XLevel : 0;

        if ( Level )
        {
            FVector NewLocation(Actor->Location.X, Actor->Location.Y,
                unk_c8 * Entry.unk_4 + Entry.unk_8);

            if ( NewLocation.Z != Actor->Location.Z )
            {
                Level->FarMoveActor(Actor, NewLocation);
            }
        }
    }
}
