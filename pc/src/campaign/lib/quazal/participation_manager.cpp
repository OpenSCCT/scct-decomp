// participation_manager.cpp -- functions at file offsets 0x4d6340 to 0x4d6950.

#include "participation_item.h"

// File offset 0x4d6340, VA 0x10dd6340: it walks the circular list whose head node is at offset 8
// and passes Value to the method at 0x10d91080 of the object each node holds in place. The class,
// structure, method, member and parameter names are invented; the offset and the bytes are the
// binary's.

struct UnkType_10dd6340_Node
{
    UnkType_10dd6340_Node* unk_0;
    UnkType_10dd6340_Node* unk_4;
    UnkType_10dd6340_Item unk_8;
};

class UnkType_10dd6340
{
public:
    int unk_0;
    int unk_4;
    UnkType_10dd6340_Node* unk_8;

    void Unk_10dd6340(int Value);
};

// UnkType_10dd6340::Unk_10dd6340
void UnkType_10dd6340::Unk_10dd6340(int Value)
{
    UnkType_10dd6340_Node* Node;

    for ( Node = unk_8->unk_0; Node != unk_8; Node = Node->unk_0 )
    {
        Node->unk_8.Unk_10d91080(Value);
    }
}

// File offset 0x4d6520, VA 0x10dd6520: the constructor builds the member at offset 4, whose inline
// constructor stores the result of its method at 0x10d80c50 at its offset 4 and clears its offset
// 8. The class, method and member names are invented; the offset and the bytes are the binary's.

class UnkType_10d80c50
{
public:
    int unk_0;
    int unk_4;
    int unk_8;

    UnkType_10d80c50()
    {
        unk_4 = Unk_10d80c50();
        unk_8 = 0;
    }

    int Unk_10d80c50();
};

class UnkType_10dd6520
{
public:
    int unk_0;
    UnkType_10d80c50 unk_4;

    UnkType_10dd6520();
};

// UnkType_10dd6520::UnkType_10dd6520
UnkType_10dd6520::UnkType_10dd6520()
{
}

// File offset 0x4d6540, VA 0x10dd6540: the constructor installs the vtable at 0x11145208 and builds
// the member at offset 4, whose inline constructor stores the result of its method at 0x10dd6030 at
// its offset 4 and clears its offset 8. The class, method and member names are invented; the offset
// and the bytes are the binary's.

class UnkType_10dd6030
{
public:
    int unk_0;
    int unk_4;
    int unk_8;

    UnkType_10dd6030()
    {
        unk_4 = Unk_10dd6030();
        unk_8 = 0;
    }

    int Unk_10dd6030();
};

class UnkType_10dd6540
{
public:
    UnkType_10dd6030 unk_4;

    UnkType_10dd6540();

    virtual void VirtualSlot0();
};

// UnkType_10dd6540::UnkType_10dd6540
UnkType_10dd6540::UnkType_10dd6540()
{
}

// File offset 0x4d6950, VA 0x10dd6950: the constructor stores First at offset 0 and Second at
// offset 4 and copies Third into the member at offset 8 with the constructor at 0x10daa830. The
// class, member and parameter names are invented; the offset and the bytes are the binary's.

class UnkType_10dd6950_Member
{
public:
    int unk_0;

    UnkType_10dd6950_Member(const UnkType_10dd6950_Member& Other);
};

class UnkType_10dd6950
{
public:
    int unk_0;
    int unk_4;
    UnkType_10dd6950_Member unk_8;

    UnkType_10dd6950(int First, int Second, const UnkType_10dd6950_Member& Third);
};

// UnkType_10dd6950::UnkType_10dd6950
UnkType_10dd6950::UnkType_10dd6950(int First, int Second, const UnkType_10dd6950_Member& Third)
    : unk_0(First),
      unk_4(Second),
      unk_8(Third)
{
}
