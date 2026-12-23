// versus_ubi_room_list.h -- the lists of rooms the ubi.com client keeps (Versus)
#ifndef VERSUS_UBI_ROOM_LIST_H
#define VERSUS_UBI_ROOM_LIST_H

#include "versus_malloc.h"
#include "versus_game_service_room.h"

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

// The list under the name versus_gameservice.h has for it.
struct FGameServiceMatchList {
    struct FGameServiceMatchNode *&Remove(struct FGameServiceMatchNode *&Node);
    void RemoveAll();
};

class FRoomList {
public:
    FRoomList() : bInitialized(0) { Init(); }
    void Init();
    FRoomNode **Add();
    FRoomNode *&Remove(FRoomNode *&Node)
    {
        FGameServiceMatchList *List = (FGameServiceMatchList *)this;
        return (FRoomNode *&)List->Remove((FGameServiceMatchNode *&)Node);
    }
    void RemoveAll() { ((FGameServiceMatchList *)this)->RemoveAll(); }
    FRoomNode *Begin() { return Current.Node = Head->Next; }
    FRoomNode *End() { return Current.Node = Head; }

    FRoomNode *Free;
    FRoomNode *Head;
    FRoomCursor Current;
    INT Count;
    INT bInitialized;
};

#endif
