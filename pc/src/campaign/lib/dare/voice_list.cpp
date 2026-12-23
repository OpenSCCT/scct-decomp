// voice_list.cpp -- functions at file offsets 0x76d050 to 0x76d330.

// File offset 0x76d050, VA 0x1106d050: Given a pointer to an object pointer, it deletes the object
// through its virtual destructor (vtable slot 16, called with the deleting flag 1) when the pointer
// is set, and clears the pointer. It has no this pointer. The class and function names are
// invented; the offset and the slot are the binary's.

class UnkType_1106d050
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5();
    virtual void VirtualSlot6();
    virtual void VirtualSlot7();
    virtual void VirtualSlot8();
    virtual void VirtualSlot9();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual ~UnkType_1106d050();
};

// Unk_1106d050
void Unk_1106d050(UnkType_1106d050** Object)
{
    if ( *Object != 0 )
    {
        delete *Object;
        *Object = 0;
    }
}

// File offset 0x76d2e0, VA 0x1106d2e0: it walks the singly linked list at 0x20 for a record whose
// word at 0x24 is its argument and returns it; failing that it takes the first record whose word at
// 0x20 is zero, stores the argument at its 0x24 and returns it; otherwise it returns null. The
// class, method and member names are invented; the offset and the bytes are the binary's.

struct UnkType_1106d2e0_Record
{
    unsigned char unk_0[0x20];
    int unk_20;
    int unk_24;
};

struct UnkType_1106d2e0_Node
{
    UnkType_1106d2e0_Node* unk_0;
    int unk_4;
    UnkType_1106d2e0_Record* unk_8;
};

class UnkType_1106d2e0
{
public:
    UnkType_1106d2e0_Record* Unk_1106d2e0(int Value);

    unsigned char unk_0[0x20];
    UnkType_1106d2e0_Node* unk_20;
};

// UnkType_1106d2e0::Unk_1106d2e0
UnkType_1106d2e0_Record* UnkType_1106d2e0::Unk_1106d2e0(int Value)
{
    UnkType_1106d2e0_Node* Node;
    UnkType_1106d2e0_Node* Current;
    UnkType_1106d2e0_Record* Record;

    Node = unk_20;
    while ( Node != 0 )
    {
        Current = Node;
        Node = Node->unk_0;
        Record = Current->unk_8;
        if ( Record->unk_24 == Value )
        {
            return Record;
        }
    }
    Node = unk_20;
    while ( Node != 0 )
    {
        Current = Node;
        Node = Node->unk_0;
        Record = Current->unk_8;
        if ( Record->unk_20 == 0 )
        {
            Record->unk_24 = Value;
            return Record;
        }
    }
    return 0;
}

// File offset 0x76d330, VA 0x1106d330: it walks the list that starts at the pointer at 0x20,
// following each node's pointer at 0x0, and calls the method at VA 0x11072bb0 on the object at 0x14
// of the item at 0x8 of every node. The type, method and member names are invented; the offsets and
// the callee's address are the binary's.

class UnkType_1106d330_Target
{
public:
    void Unk_11072bb0();
};

struct UnkType_1106d330_Item
{
    unsigned char unk_0[0x14];
    UnkType_1106d330_Target* unk_14;
};

struct UnkType_1106d330_Node
{
    UnkType_1106d330_Node* unk_0;
    int unk_4;
    UnkType_1106d330_Item* unk_8;
};

class UnkType_1106d330
{
public:
    void Unk_1106d330();

    unsigned char unk_0[0x20];
    UnkType_1106d330_Node* unk_20;
};

// UnkType_1106d330::Unk_1106d330
void UnkType_1106d330::Unk_1106d330()
{
    UnkType_1106d330_Node* Node;
    UnkType_1106d330_Node* Current;

    Node = unk_20;
    while ( Node != 0 )
    {
        Current = Node;
        Node = Node->unk_0;
        Current->unk_8->unk_14->Unk_11072bb0();
    }
}
