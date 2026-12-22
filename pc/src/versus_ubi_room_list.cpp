// versus_ubi_room_list.cpp -- the lists of rooms the ubi.com client keeps
//
// Both lists of an object are rings whose first node holds no room. Names are ours.
#include "versus_build.h"
#include "versus_ubi_arrays.h"
#include "versus_game_service_room.h"

extern "C" void *__cdecl memset(void *Dest, int Value, unsigned int Count);
#pragma intrinsic(memset)


enum { NUM_FREE_ROOMS = 128 };

struct FRoomNode : public FRoomInfo {
    static FRoomNode *Create()
    {
        FRoomNode *Node = (FRoomNode *)GMalloc->Malloc(sizeof(FRoomNode),
            L"[GAMESERVICE] New Room object");
        if (Node)
            memset(Node, 0, sizeof(*Node));
        return Node;
    }

    // Puts the node before another one.
    void Link(FRoomNode *Before)
    {
        Next = Before;
        FRoomNode *Last = Before->Prev;
        Prev = Last;
        Last->Next = this;
        Before->Prev = this;
    }
    void Unlink()
    {
        Prev->Next = Next;
        Next->Prev = Prev;
        Prev = Next = 0;
    }

    FRoomNode *Next;
    FRoomNode *Prev;
};

class FRoomList {
public:
    void Init();
    FRoomNode **Add();

    FRoomNode *Free;
    FRoomNode *Head;
    FRoomNode *Current;
    INT Count;
    INT bInitialized;
};

// FRoomList::Init
void FRoomList::Init()
{
    if (bInitialized)
        return;
    bInitialized = 1;
    Count = 0;
    Free = FRoomNode::Create();
    Free->Next = Free;
    Free->Prev = Free;
    for (INT i = 0; i < NUM_FREE_ROOMS; i++) {
        FRoomNode *Node = FRoomNode::Create();
        Node->Link(Free);
    }
    Head = FRoomNode::Create();
    Head->Next = Head;
    Head->Prev = Head;
}

// FRoomList::Add: takes a free node, or a new one, and puts it at the end.
FRoomNode **FRoomList::Add()
{
    FRoomNode *Node = Free;
    if (Node->Next != Node) {
        Free = Node->Next;
        Node->Unlink();
    } else {
        Node = FRoomNode::Create();
    }
    memset(Node, 0, sizeof(FRoomInfo));
    Node->Link(Head);
    Count++;
    Current = Node;
    return &Current;
}

// Scaffolding for the link, not part of the unit.
void Driver_RoomList(FRoomList *List, INT *Values)
{
    List[0].Init();
    List[1].Init();
    Values[0] = (*List[0].Add())->RoomId;
    Values[1] = (*List[1].Add())->RoomId;
}

// Somewhere in the program the allocator's address is taken, so a store through a pointer may
// change GMalloc. The link sees it only here.
FMalloc **Driver_AllocatorAddress()
{
    return &GMalloc;
}
