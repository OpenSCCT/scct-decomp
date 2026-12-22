// versus_level_compact_lists_link.cpp -- ULevel's actor lists, linked in as context
//
// The two functions of the units at 0x11aa20 and 0x11aa80, under the class the callers know them
// by. They give ULevel::CompactLists retail's convention, the level in esi. Never a unit of its
// own.
#include "versus_core_objects.h"

class AActor;

struct FMarkedActor {
    BYTE  unk_0[0x2e8];
    DWORD Flags;                    // 0x8000: about to go
};

// An actor list with a word that no recovered code reads.
struct FActorList {
    FArray Actors;
    INT    unk_c;
};

class ULevel {
public:
    BYTE       unk_0[0x2c];
    FArray     Actors;              // +0x2c
    BYTE       unk_38[0x5c - 0x38];
    FActorList Lists[9];            // +0x5c
    BYTE       unk_ec[0x138 - 0xec];
    DWORD      DirtyLists;          // +0x138
    BYTE       unk_13c[0x3a5c - 0x13c];
    INT        FirstDynamicActor;   // +0x3a5c

    void CompactLists();
};

INT CompactActorList(FArray *List, INT Out)
{
    for (INT i = Out; i < List->ArrayNum; i++) {
        FMarkedActor *Actor = ((FMarkedActor **)List->Data)[i];
        if (Actor && !(Actor->Flags & 0x8000)) {
            if (Out != i)
                ((FMarkedActor **)List->Data)[Out] = Actor;
            Out++;
        }
    }
    if (Out != List->ArrayNum) {
        List->Remove(Out, List->ArrayNum - Out, 4);
        return 1;
    }
    return 0;
}

void ULevel::CompactLists()
{
    if (DirtyLists) {
        CompactActorList(&Actors, FirstDynamicActor);
        if (DirtyLists & 0x8)
            CompactActorList(&Lists[0].Actors, 0);
        if (DirtyLists & 0x10)
            CompactActorList(&Lists[1].Actors, 0);
        if (DirtyLists & 0x20)
            CompactActorList(&Lists[2].Actors, 0);
        if (DirtyLists & 0x40)
            CompactActorList(&Lists[3].Actors, 0);
        if (DirtyLists & 0x80)
            CompactActorList(&Lists[4].Actors, 0);
        if (DirtyLists & 0x100)
            CompactActorList(&Lists[5].Actors, 0);
        if (DirtyLists & 0x200)
            CompactActorList(&Lists[6].Actors, 0);
        if (DirtyLists & 0x400)
            CompactActorList(&Lists[7].Actors, 0);
        if (DirtyLists & 0x800)
            CompactActorList(&Lists[8].Actors, 0);
        DirtyLists = 0;
    }
}
