// versus_ubi_room_list.cpp -- the lists of rooms the ubi.com client keeps
//
// Both lists of an object are rings whose first node holds no room. Names are ours.
#include "versus_build.h"
#include "versus_ubi_arrays.h"
#include "versus_ubi_room_list.h"

enum { NUM_FREE_ROOMS = 128 };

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
    Current.Node = Node;
    return &Current.Node;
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
