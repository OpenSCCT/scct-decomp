// sndmanager.cpp -- functions at file offsets 0x756c80 to 0x7583c0.

// File offset 0x756c80, VA 0x11056c80: for the argument 1 it sets the words at 0x94 and 0x98 to 1
// and 0 and returns 1; for 3 it sets them to 3 and 2 and returns 1; for any other value it sets
// them to 1 and 0 and returns 0. The class, method and member names are invented; the offset and
// the bytes are the binary's.

class UnkType_11056c80
{
public:
    int Unk_11056c80(int Value);

    unsigned char unk_0[0x94];
    int unk_94;
    int unk_98;
};

// UnkType_11056c80::Unk_11056c80
int UnkType_11056c80::Unk_11056c80(int Value)
{
    switch ( Value )
    {
    case 1:
        unk_94 = 1;
        unk_98 = 0;
        return 1;
    case 3:
        unk_98 = 2;
        unk_94 = 3;
        return 1;
    }
    unk_94 = 1;
    unk_98 = 0;
    return 0;
}

// File offset 0x757190, VA 0x11057190: it asks the function at VA 0x11063530 to create an object
// from the third argument, the word the second points to and the fourth; on success it stores the
// object at 0xc of the record and returns 1. On failure, when the record's word at 0xc is set, it
// passes the local result to the function at VA 0x110634d0 and clears that word, and returns 0. The
// type and function names are invented; the offsets and the addresses are the binary's.

class UnkType_11057190_Object;

int Unk_11063530(UnkType_11057190_Object** Object, int Value, int Key, int Extra);

void Unk_110634d0(UnkType_11057190_Object** Object);

struct UnkType_11057190_Record
{
    unsigned char unk_0[0xc];
    UnkType_11057190_Object* unk_c;
};

// Unk_11057190
int __stdcall Unk_11057190(UnkType_11057190_Record* Record, int* Key, int Value, int Extra)
{
    UnkType_11057190_Object* Created;

    Created = 0;
    if ( Unk_11063530(&Created, Value, *Key, Extra) == 0 )
    {
        Record->unk_c = Created;
        return 1;
    }
    if ( Record->unk_c != 0 )
    {
        Unk_110634d0(&Created);
        Record->unk_c = 0;
    }
    return 0;
}

// File offset 0x757240, VA 0x11057240: it returns 0xffff0000 when the object at 0xc of the record
// is missing, and otherwise the result of that object's eighth virtual method. The type and
// function names are invented; the offsets are the binary's.

class UnkType_11057240_Object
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
};

struct UnkType_11057240
{
    int unk_0;
    int unk_4;
    int unk_8;
    UnkType_11057240_Object* unk_c;
};

// Unk_11057240
int __stdcall Unk_11057240(UnkType_11057240* Record)
{
    if ( Record->unk_c == 0 )
    {
        return 0xffff0000;
    }
    return Record->unk_c->VirtualSlot7();
}

// File offset 0x757fb0, VA 0x11057fb0: it copies selected words of one record into another of a
// different layout, member by member. It has no this pointer. The class, function and member names
// are invented; the offset and the bytes are the binary's.

struct UnkType_11057fb0_Source
{
    int unk_0;
    int unk_4;
    unsigned char unk_8[0x14 - 0x8];
    int unk_14;
    int unk_18;
    int unk_1c;
    int unk_20;
    int unk_24;
    int unk_28;
    int unk_2c;
    int unk_30;
    int unk_34;
    int unk_38;
    int unk_3c;
    int unk_40;
    int unk_44;
    int unk_48;
    int unk_4c;
    int unk_50;
    int unk_54;
    int unk_58;
};

struct UnkType_11057fb0_Target
{
    int unk_0;
    int unk_4;
    int unk_8;
    int unk_c;
    int unk_10;
    int unk_14;
    int unk_18;
    int unk_1c;
    int unk_20;
    int unk_24;
    int unk_28;
    int unk_2c;
    int unk_30;
    int unk_34;
    int unk_38;
    int unk_3c;
    int unk_40;
    int unk_44;
    int unk_48;
    int unk_4c;
    int unk_50;
};

// Unk_11057fb0
void Unk_11057fb0(const UnkType_11057fb0_Source* Source, UnkType_11057fb0_Target* Target)
{
    Target->unk_0 = Source->unk_0;
    Target->unk_4 = Source->unk_4;
    Target->unk_8 = Source->unk_14;
    Target->unk_18 = Source->unk_20;
    Target->unk_1c = Source->unk_24;
    Target->unk_10 = Source->unk_18;
    Target->unk_14 = Source->unk_1c;
    Target->unk_34 = Source->unk_3c;
    Target->unk_38 = Source->unk_40;
    Target->unk_3c = Source->unk_44;
    Target->unk_20 = Source->unk_28;
    Target->unk_24 = Source->unk_2c;
    Target->unk_28 = Source->unk_30;
    Target->unk_2c = Source->unk_34;
    Target->unk_30 = Source->unk_38;
    Target->unk_40 = Source->unk_48;
    Target->unk_44 = Source->unk_4c;
    Target->unk_48 = Source->unk_50;
    Target->unk_4c = Source->unk_54;
    Target->unk_50 = Source->unk_58;
}

// File offset 0x758300, VA 0x11058300: it returns 0 when the tenth virtual method of the record's
// object at 0xc gives 0. Otherwise it stores at 0x14 of the record a handle for that result: from
// the first virtual method of the object at 0x50 when the record's word at 0x10 is set (failing on
// -1), and from the function at VA 0x11053c40 with the word the second argument points to and the
// third argument otherwise (failing on 0xffff). It returns 1, or 0 on failure. The class, method
// and member names are invented; the offsets and the callee's address are the binary's.

class UnkType_11058300_Source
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
    virtual int VirtualSlot9();
};

class UnkType_11058300_Opener
{
public:
    virtual int VirtualSlot0(int Value);
};

struct UnkType_11058300_Record
{
    unsigned char unk_0[0xc];
    UnkType_11058300_Source* unk_c;
    int unk_10;
    int unk_14;
};

int Unk_11053c40(int Value, int Key, int Extra);

class UnkType_11058300
{
public:
    int Unk_11058300(UnkType_11058300_Record* Record, int* Key, int Extra);

    unsigned char unk_0[0x50];
    UnkType_11058300_Opener* unk_50;
};

// UnkType_11058300::Unk_11058300
int UnkType_11058300::Unk_11058300(UnkType_11058300_Record* Record, int* Key, int Extra)
{
    int Value;

    Value = Record->unk_c->VirtualSlot9();
    if ( Value != 0 )
    {
        if ( Record->unk_10 != 0 )
        {
            Record->unk_14 = unk_50->VirtualSlot0(Value);
            if ( Record->unk_14 != -1 )
            {
                return 1;
            }
        }
        else
        {
            Record->unk_14 = Unk_11053c40(Value, *Key, Extra);
            if ( Record->unk_14 != 0xffff )
            {
                return 1;
            }
        }
    }
    return 0;
}

// File offset 0x7583c0, VA 0x110583c0: it does not read this. It returns whether the word at 0x14
// of its argument differs from -1 when the word at 0x10 is non-zero, and from 0xffff otherwise. The
// class, method and member names are invented; the offset and the bytes are the binary's.

struct UnkType_110583c0_Arg
{
    unsigned char unk_0[0x10];
    int unk_10;
    int unk_14;
};

class UnkType_110583c0
{
public:
    int Unk_110583c0(UnkType_110583c0_Arg* Arg);
};

// UnkType_110583c0::Unk_110583c0
int UnkType_110583c0::Unk_110583c0(UnkType_110583c0_Arg* Arg)
{
    if ( Arg->unk_10 != 0 )
    {
        return Arg->unk_14 != -1;
    }
    return Arg->unk_14 != 0xffff;
}
