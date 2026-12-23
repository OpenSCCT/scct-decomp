// station_containers.cpp -- functions at file offsets 0x4b9980 to 0x4b9cc0.

// File offset 0x4b9980, VA 0x10db9980: it walks the circular list whose head node is at offset 0x14
// and passes Value to the method at 0x10da4860 of the object each node holds. The class, structure,
// method, member and parameter names are invented; the offset and the bytes are the binary's.

class UnkType_10db9980_Item
{
public:
    void Unk_10da4860(int Value);
};

struct UnkType_10db9980_Node
{
    UnkType_10db9980_Node* unk_0;
    UnkType_10db9980_Node* unk_4;
    UnkType_10db9980_Item* unk_8;
};

class UnkType_10db9980
{
public:
    unsigned char unk_0[0x14];
    UnkType_10db9980_Node* unk_14;

    void Unk_10db9980(int Value);
};

// UnkType_10db9980::Unk_10db9980
void UnkType_10db9980::Unk_10db9980(int Value)
{
    UnkType_10db9980_Node* Node;

    for ( Node = unk_14->unk_0; Node != unk_14; Node = Node->unk_0 )
    {
        Node->unk_8->Unk_10da4860(Value);
    }
}

// File offset 0x4b9cc0, VA 0x10db9cc0: the constructor builds the members at offsets 0 and 0x10,
// whose inline constructors store the results of their methods at 0x10db94d0 and 0x10db95b0 at
// their offset 4 and clear their offset 8. The class, method and member names are invented; the
// offset and the bytes are the binary's.

class UnkType_10db94d0
{
public:
    int unk_0;
    int unk_4;
    int unk_8;
    int unk_c;

    UnkType_10db94d0()
    {
        unk_4 = Unk_10db94d0();
        unk_8 = 0;
    }

    int Unk_10db94d0();
};

class UnkType_10db95b0
{
public:
    int unk_0;
    int unk_4;
    int unk_8;

    UnkType_10db95b0()
    {
        unk_4 = Unk_10db95b0();
        unk_8 = 0;
    }

    int Unk_10db95b0();
};

class UnkType_10db9cc0
{
public:
    UnkType_10db94d0 unk_0;
    UnkType_10db95b0 unk_10;

    UnkType_10db9cc0();
};

// UnkType_10db9cc0::UnkType_10db9cc0
UnkType_10db9cc0::UnkType_10db9cc0()
{
}
