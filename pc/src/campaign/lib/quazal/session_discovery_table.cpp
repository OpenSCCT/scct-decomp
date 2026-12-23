// session_discovery_table.cpp -- functions at file offsets 0x4b6790 to 0x4b6ba0.

// File offset 0x4b6790, VA 0x10db6790: the constructor stores First at offset 0 and Second at
// offset 4 and builds the member at offset 8 from Third with the constructor at 0x10d8af70. The
// class, member and parameter names are invented; the offset and the bytes are the binary's.

class UnkType_10db6790_Member
{
public:
    int unk_0;

    UnkType_10db6790_Member(int Value);
};

class UnkType_10db6790
{
public:
    int unk_0;
    int unk_4;
    UnkType_10db6790_Member unk_8;

    UnkType_10db6790(int First, int Second, int Third);
};

// UnkType_10db6790::UnkType_10db6790
UnkType_10db6790::UnkType_10db6790(int First, int Second, int Third)
    : unk_0(First),
      unk_4(Second),
      unk_8(Third)
{
}

// File offset 0x4b6b70, VA 0x10db6b70: it walks the circular list whose head node is at offset 8
// and makes the virtual call in slot 2 on the object each node holds. The class, structure and
// member names are invented; the offset and the bytes are the binary's.

class UnkType_10db6b70_Item
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
};

struct UnkType_10db6b70_Node
{
    UnkType_10db6b70_Node* unk_0;
    UnkType_10db6b70_Node* unk_4;
    UnkType_10db6b70_Item* unk_8;
};

class UnkType_10db6b70
{
public:
    int unk_0;
    int unk_4;
    UnkType_10db6b70_Node* unk_8;

    void Unk_10db6b70();
};

// UnkType_10db6b70::Unk_10db6b70
void UnkType_10db6b70::Unk_10db6b70()
{
    UnkType_10db6b70_Node* Node;

    for ( Node = unk_8->unk_0; Node != unk_8; Node = Node->unk_0 )
    {
        Node->unk_8->VirtualSlot2();
    }
}

// File offset 0x4b6ba0, VA 0x10db6ba0: it walks the circular list whose head node is at offset 8
// and makes the virtual call in slot 3 on the object each node holds. The class, structure and
// member names are invented; the offset and the bytes are the binary's.

class UnkType_10db6ba0_Item
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
};

struct UnkType_10db6ba0_Node
{
    UnkType_10db6ba0_Node* unk_0;
    UnkType_10db6ba0_Node* unk_4;
    UnkType_10db6ba0_Item* unk_8;
};

class UnkType_10db6ba0
{
public:
    int unk_0;
    int unk_4;
    UnkType_10db6ba0_Node* unk_8;

    void Unk_10db6ba0();
};

// UnkType_10db6ba0::Unk_10db6ba0
void UnkType_10db6ba0::Unk_10db6ba0()
{
    UnkType_10db6ba0_Node* Node;

    for ( Node = unk_8->unk_0; Node != unk_8; Node = Node->unk_0 )
    {
        Node->unk_8->VirtualSlot3();
    }
}
