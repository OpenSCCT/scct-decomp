// resource_requests.cpp -- functions at file offsets 0x74be30 to 0x74bf10.

// File offset 0x74be30, VA 0x1104be30: when the word at 0x8 of its argument is non-zero it returns
// whether the word at 0x8 of the object this object's first word points to is the argument;
// otherwise it returns whether the unsigned word at 0x8 of this object is at most 1. The class,
// method and member names are invented; the offset and the bytes are the binary's.

struct UnkType_1104be30_Node
{
    int unk_0;
    int unk_4;
    UnkType_1104be30_Node* unk_8;
};

class UnkType_1104be30
{
public:
    int Unk_1104be30(UnkType_1104be30_Node* Node);

    UnkType_1104be30_Node* unk_0;
    int unk_4;
    unsigned int unk_8;
};

// UnkType_1104be30::Unk_1104be30
int UnkType_1104be30::Unk_1104be30(UnkType_1104be30_Node* Node)
{
    if ( Node->unk_8 != 0 )
    {
        return unk_0->unk_8 == Node;
    }
    return unk_8 <= 1;
}

// File offset 0x74bed0, VA 0x1104bed0: it walks the singly linked list at 0x0 and, for every node
// whose record has the two argument values at 0xc and 0x8 and a zero word at 0x4, sets that word to
// 1 and the word at 0x10 to -1. The class, method and member names are invented; the offset and the
// bytes are the binary's.

struct UnkType_1104bed0_Record
{
    int unk_0;
    int unk_4;
    int unk_8;
    int unk_c;
    int unk_10;
};

struct UnkType_1104bed0_Node
{
    UnkType_1104bed0_Node* unk_0;
    int unk_4;
    UnkType_1104bed0_Record* unk_8;
};

class UnkType_1104bed0
{
public:
    void Unk_1104bed0(int First, int Second);

    UnkType_1104bed0_Node* unk_0;
};

// UnkType_1104bed0::Unk_1104bed0
void UnkType_1104bed0::Unk_1104bed0(int First, int Second)
{
    UnkType_1104bed0_Node* Node;
    UnkType_1104bed0_Node* Current;
    UnkType_1104bed0_Record* Record;

    Node = unk_0;
    while ( Node != 0 )
    {
        Current = Node;
        Node = Node->unk_0;
        Record = Current->unk_8;
        if ( Record->unk_c == First && Record->unk_8 == Second && Record->unk_4 == 0 )
        {
            Record->unk_4 = 1;
            Record->unk_10 = -1;
        }
    }
}

// File offset 0x74bf10, VA 0x1104bf10: it walks the singly linked list at 0x0 and returns the word
// at 0x10 of the first record that has the two argument values at 0xc and 0x8 and a zero word at
// 0x4, or -1 when there is none. The class, method and member names are invented; the offset and
// the bytes are the binary's.

struct UnkType_1104bf10_Record
{
    int unk_0;
    int unk_4;
    int unk_8;
    int unk_c;
    int unk_10;
};

struct UnkType_1104bf10_Node
{
    UnkType_1104bf10_Node* unk_0;
    int unk_4;
    UnkType_1104bf10_Record* unk_8;
};

class UnkType_1104bf10
{
public:
    int Unk_1104bf10(int First, int Second);

    UnkType_1104bf10_Node* unk_0;
};

// UnkType_1104bf10::Unk_1104bf10
int UnkType_1104bf10::Unk_1104bf10(int First, int Second)
{
    UnkType_1104bf10_Node* Node;
    UnkType_1104bf10_Record* Record;
    UnkType_1104bf10_Node* Current;
    int Result;

    Result = -1;
    Node = unk_0;
    while ( Node != 0 )
    {
        Current = Node;
        Node = Node->unk_0;
        Record = Current->unk_8;
        if ( Record->unk_c == First && Record->unk_8 == Second && Record->unk_4 == 0 )
        {
            Result = Record->unk_10;
            break;
        }
    }
    return Result;
}
