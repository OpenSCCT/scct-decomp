// scene_draw_lists.cpp -- functions at file offsets 0x1ef290 to 0x1f1ce0.

// File offset 0x1ef290, VA 0x10aef290: it zeroes the eight words at offsets 0x88-0xa4 of its
// argument, then zeroes the argument's word at offset 0x7c unless the object at its offset 0
// exists, has the byte 2 at offset 0x4d and nonzero words at offsets 0x184 and 0x64. It has no this
// pointer. The class, method and member names are invented; the offset and the bytes are the
// binary's.

class UnkType_10aef290_Owner
{
public:
    unsigned char unk_0[0x4d];
    unsigned char unk_4d;
    unsigned char unk_4e[0x64 - 0x4e];
    int unk_64;
    unsigned char unk_68[0x184 - 0x68];
    int unk_184;
};

class UnkType_10aef290
{
public:
    UnkType_10aef290_Owner* unk_0;
    unsigned char unk_4[0x7c - 0x4];
    int unk_7c;
    unsigned char unk_80[0x88 - 0x80];
    int unk_88;
    int unk_8c;
    int unk_90;
    int unk_94;
    int unk_98;
    int unk_9c;
    int unk_a0;
    int unk_a4;

    static void Unk_10aef290(UnkType_10aef290* Object);
};

// UnkType_10aef290::Unk_10aef290
void UnkType_10aef290::Unk_10aef290(UnkType_10aef290* Object)
{
    Object->unk_88 = 0;
    Object->unk_8c = 0;
    Object->unk_90 = 0;
    Object->unk_94 = 0;
    Object->unk_98 = 0;
    Object->unk_9c = 0;
    Object->unk_a0 = 0;
    Object->unk_a4 = 0;
    UnkType_10aef290_Owner* Owner = Object->unk_0;
    if ( !Owner || Owner->unk_4d != 2 || !Owner->unk_184 || !Owner->unk_64 )
    {
        Object->unk_7c = 0;
    }
}

// Function at VA 0x10aef360 with no this pointer, taking an owner, a device and two words. When the
// owner's node list at 0x868 is not empty it calls the device's virtual slot 19 with 1, then for
// every node sets the first word at 0x238 of the node's object, calls that object's virtual slot 5
// with the device, 0 and the second word, clears the word again and calls the device's virtual slot
// 13 with 2 and with 1, passing the owner's object's members at 0x8c and 0x0c and two 1.0 factors;
// it finishes with slot 19 and 0. The type and function names are invented.

struct UnkType_10aef360_Block
{
    int unk_0;
};

struct UnkType_10aef360_Source
{
    char unk_00[0x0c];
    UnkType_10aef360_Block unk_0c;
    char unk_10[0x8c - 0x10];
    UnkType_10aef360_Block unk_8c;
};

class UnkType_10aef360_Device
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
    virtual void VirtualSlot13(int Stage, UnkType_10aef360_Block* Block, float First,
                               float Second);
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19(int Enable);
};

class UnkType_10aef360_Object
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5(UnkType_10aef360_Device* Device, int Value, int Word);

    char unk_004[0x238 - 0x004];
    int unk_238;
};

struct UnkType_10aef360_Node
{
    UnkType_10aef360_Object* unk_0;
    UnkType_10aef360_Node* unk_4;
};

struct UnkType_10aef360_Owner
{
    UnkType_10aef360_Source* unk_000;
    char unk_004[0x868 - 0x004];
    UnkType_10aef360_Node* unk_868;
};

// Unk_10aef360
void Unk_10aef360(UnkType_10aef360_Owner* Owner, UnkType_10aef360_Device* Device, int First,
                  int Second)
{
    UnkType_10aef360_Node* Node = Owner->unk_868;
    if ( Node )
    {
        Device->VirtualSlot19(1);
        for ( ; Node; Node = Node->unk_4 )
        {
            Node->unk_0->unk_238 = First;
            Node->unk_0->VirtualSlot5(Device, 0, Second);
            Node->unk_0->unk_238 = 0;
            Device->VirtualSlot13(2, &Owner->unk_000->unk_8c, 1.0f, 1.0f);
            Device->VirtualSlot13(1, &Owner->unk_000->unk_0c, 1.0f, 1.0f);
        }
        Device->VirtualSlot19(0);
    }
}

// Function at VA 0x10af1ce0 with no this pointer. It returns true when the first object's slot 7
// returns nonzero, the flag is set, the word at 0x428 of the object reached through the first
// object's 0x04 and 0x30 members is not 9, the second object's word at 0x54 is zero, and the list
// reached through the first object's member at 0x234 (head at 0x8a4) holds a node whose first word
// equals the key; otherwise false. The class, function and member names are invented.

struct UnkType_10af1ce0_Node
{
    int Key;
    UnkType_10af1ce0_Node* Next;
};

struct UnkType_10af1ce0_Owner
{
    char unk_000[0x8a4];
    UnkType_10af1ce0_Node* unk_8a4;
};

struct UnkType_10af1ce0_State
{
    char unk_000[0x428];
    int unk_428;
};

struct UnkType_10af1ce0_Link
{
    char unk_00[0x30];
    UnkType_10af1ce0_State* unk_30;
};

class UnkType_10af1ce0_Subject
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5();
    virtual void VirtualSlot6();
    virtual int VirtualSlot7();

    UnkType_10af1ce0_Link* unk_004;
    char unk_008[0x234 - 0x008];
    UnkType_10af1ce0_Owner* unk_234;
};

struct UnkType_10af1ce0_Other
{
    char unk_00[0x54];
    int unk_54;
};

// Unk_10af1ce0
bool Unk_10af1ce0(UnkType_10af1ce0_Subject* Subject, UnkType_10af1ce0_Other* Other, int bFlag,
                  int Key)
{
    if ( Subject->VirtualSlot7() && bFlag && Subject->unk_004->unk_30->unk_428 != 9
         && Other->unk_54 == 0 )
    {
        UnkType_10af1ce0_Node* Node;
        for ( Node = Subject->unk_234->unk_8a4; Node != 0; Node = Node->Next )
        {
            if ( Node->Key == Key )
            {
                return true;
            }
        }
    }
    return false;
}
