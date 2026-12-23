// ubi_room_list.h -- the lists of rooms the ubi.com client keeps (Versus)
#ifndef VERSUS_SERVICE_UBI_ROOM_LIST_H
#define VERSUS_SERVICE_UBI_ROOM_LIST_H

#include "../core/memory_allocator.h"
#include "game_service_room.h"

// Class and member names are ours.

extern "C" void *__cdecl memset(void *Dest, int Value, unsigned int Count);
#pragma intrinsic(memset)

// A room and the links it hangs on.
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

// A place in the list.
struct FRoomCursor {
    FRoomCursor() : Node(0) {}

    FRoomNode *Node;
};

class FRoomList {
public:
    FRoomList() : bInitialized(0) { Init(); }
    void Init();
    FRoomNode **Add();
    // Moves a room to the free list and Node to the room after it.
    FRoomNode *&Remove(FRoomNode *&Node)
    {
        if (Node != Head) {
            FRoomNode *Removed = Node;
            Node = Node->Next;
            Removed->Unlink();
            Count--;
            Removed->Link(Free);
        }
        return Node;
    }
    void RemoveAll();
    FRoomNode *Begin() { return Current.Node = Head->Next; }
    FRoomNode *End() { return Current.Node = Head; }

    FRoomNode *Free;
    FRoomNode *Head;
    FRoomCursor Current;
    INT Count;
    INT bInitialized;
};

#endif
