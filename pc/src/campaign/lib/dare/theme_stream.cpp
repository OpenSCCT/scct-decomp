// theme_stream.cpp -- functions at file offsets 0x766170 to 0x767110.

// Thiscall method at VA 0x11066170: when the member at 0x04 is not -1, passes it to the cdecl
// function at VA 0x1104a100. The class, method and function names are invented.

void Unk_1104a100(int Value);

class UnkType_11066170
{
public:
    void Unk_11066170();

private:
    int unk_00;
    int unk_04;
};

// UnkType_11066170::Unk_11066170
void UnkType_11066170::Unk_11066170()
{
    if ( unk_04 != -1 )
    {
        Unk_1104a100(unk_04);
    }
}

// Thiscall method at VA 0x11066180: when the member at 0x04 is not -1, passes it to the cdecl
// function at VA 0x1104a0d0. The class, method and function names are invented.

void Unk_1104a0d0(int Value);

class UnkType_11066180
{
public:
    void Unk_11066180();

private:
    int unk_00;
    int unk_04;
};

// UnkType_11066180::Unk_11066180
void UnkType_11066180::Unk_11066180()
{
    if ( unk_04 != -1 )
    {
        Unk_1104a0d0(unk_04);
    }
}

// File offset 0x766940, VA 0x11066940: the first object it is given is stored at 0x10 when that
// member is clear. Otherwise the object at 0x18 that is set is passed to the method at VA
// 0x110666a0 of the member at 0x20, the new object is stored at 0x18, and when the first item
// (method at VA 0x11067220) of the object at 0x10 has the kind 3 at 0x28 the method at VA
// 0x110664b0 runs. Either way the stored object then takes the word at 0xd8 of the record through
// its method at VA 0x110671f0. The class, method and member names are invented; the offsets and the
// addresses are the binary's.

struct UnkType_11066940_Item
{
    unsigned char unk_0[0x28];
    int unk_28;
};

class UnkType_11066940_Iterator
{
public:
    UnkType_11066940_Iterator();

    UnkType_11066940_Item* unk_0;
};

class UnkType_11066940_Object
{
public:
    void Unk_110671f0(int Value);
    UnkType_11066940_Iterator Unk_11067220();
};

class UnkType_11066940_List
{
public:
    void Unk_110666a0(UnkType_11066940_Object* Object);
};

struct UnkType_11066940_Record
{
    unsigned char unk_0[0xd8];
    int unk_d8;
};

class UnkType_11066940
{
public:
    void Unk_110664b0();
    void Unk_11066940(UnkType_11066940_Object* Object, UnkType_11066940_Record* Record);

    unsigned char unk_0[0x10];
    UnkType_11066940_Object* unk_10;
    unsigned char unk_14[0x18 - 0x14];
    UnkType_11066940_Object* unk_18;
    unsigned char unk_1c[0x20 - 0x1c];
    UnkType_11066940_List unk_20;
};

// UnkType_11066940::Unk_11066940
void UnkType_11066940::Unk_11066940(UnkType_11066940_Object* Object,
                                    UnkType_11066940_Record* Record)
{
    if ( unk_10 == 0 )
    {
        unk_10 = Object;
        Object->Unk_110671f0(Record->unk_d8);
        return;
    }
    if ( unk_18 != 0 )
    {
        unk_20.Unk_110666a0(unk_18);
    }
    unk_18 = Object;
    if ( unk_10->Unk_11067220().unk_0->unk_28 == 3 )
    {
        Unk_110664b0();
    }
    unk_18->Unk_110671f0(Record->unk_d8);
}

// File offset 0x766ec0, VA 0x11066ec0: it returns 1 when its argument equals the word at 0x10 or at
// 0x18, or the word at 0x8 of any node of the singly linked list at 0x20, and 0 otherwise. The
// class, method and member names are invented; the offset and the bytes are the binary's.

struct UnkType_11066ec0_Node
{
    UnkType_11066ec0_Node* unk_0;
    int unk_4;
    int unk_8;
};

class UnkType_11066ec0
{
public:
    int Unk_11066ec0(int Value);

    unsigned char unk_0[0x10];
    int unk_10;
    int unk_14;
    int unk_18;
    int unk_1c;
    UnkType_11066ec0_Node* unk_20;
};

// UnkType_11066ec0::Unk_11066ec0
int UnkType_11066ec0::Unk_11066ec0(int Value)
{
    UnkType_11066ec0_Node* Node;

    if ( Value == unk_10 || Value == unk_18 )
    {
        return 1;
    }
    for ( Node = unk_20; Node != 0; Node = Node->unk_0 )
    {
        if ( Node->unk_8 == Value )
        {
            return 1;
        }
    }
    return 0;
}

// File offset 0x767110, VA 0x11067110: when the handle at 0x4 is not -1 it passes it to the
// function at VA 0x1104a0a0; it then sets the handle to -1 and calls the method at VA 0x11066f00 on
// the member at 0x34 and the method at VA 0x11066820 on the member at 0x20. The class, method and
// member names are invented; the offsets and the addresses are the binary's.

void Unk_1104a0a0(int Handle);

class UnkType_11067110_First
{
public:
    void Unk_11066f00();
};

class UnkType_11067110_Second
{
public:
    void Unk_11066820();

    unsigned char unk_0[0x14];
};

class UnkType_11067110
{
public:
    void Unk_11067110();

    int unk_0;
    int unk_4;
    unsigned char unk_8[0x20 - 0x8];
    UnkType_11067110_Second unk_20;
    UnkType_11067110_First unk_34;
};

// UnkType_11067110::Unk_11067110
void UnkType_11067110::Unk_11067110()
{
    if ( unk_4 != -1 )
    {
        Unk_1104a0a0(unk_4);
    }
    unk_4 = -1;
    unk_34.Unk_11066f00();
    unk_20.Unk_11066820();
}
