// track_player.cpp -- functions at file offsets 0x763680 to 0x764310.

// File offset 0x763680, VA 0x11063680: in the array of 20-byte entries described by the object at
// 0x8c (pointer at 0x0, count at 0x4) it returns the entry whose first word is its argument;
// failing that, unless the argument is -1, the first entry whose first word is -1; otherwise null.
// The class, method and member names are invented; the offset and the bytes are the binary's.

struct UnkType_11063680_Entry
{
    int unk_0;
    unsigned char unk_4[0x14 - 0x4];
};

struct UnkType_11063680_Array
{
    UnkType_11063680_Entry* unk_0;
    int unk_4;
};

class UnkType_11063680
{
public:
    UnkType_11063680_Entry* Unk_11063680(int Key);

    unsigned char unk_0[0x8c];
    UnkType_11063680_Array* unk_8c;
};

// UnkType_11063680::Unk_11063680
UnkType_11063680_Entry* UnkType_11063680::Unk_11063680(int Key)
{
    UnkType_11063680_Entry* Entries;
    UnkType_11063680_Entry* Entry;
    int Index;

    Entries = unk_8c->unk_0;
    Entry = Entries;
    for ( Index = 0; Index < unk_8c->unk_4; Index++, Entry++ )
    {
        if ( Entry->unk_0 == Key )
        {
            return Entry;
        }
    }
    if ( Key != -1 )
    {
        Entry = Entries;
        for ( Index = 0; Index < unk_8c->unk_4; Index++, Entry++ )
        {
            if ( Entry->unk_0 == -1 )
            {
                return Entry;
            }
        }
    }
    return 0;
}

// File offset 0x7637c0, VA 0x110637c0: when the handle at 0xa4 is -1 it stores there the result of
// the method at VA 0x1106d940 of the object at 0x78 on the word at 0x68 and its argument; when the
// word at 0x44 is set and the handle at 0xa8 is -1 it stores there the result of the first virtual
// method of the object at 0x84 on the word at 0x6c. It returns 0 when either result is -1 and 1
// otherwise. The class, method and member names are invented; the offsets and the addresses are the
// binary's.

class UnkType_110637c0_Opener
{
public:
    int Unk_1106d940(int Context, int Value);
};

class UnkType_110637c0_Source
{
public:
    virtual int VirtualSlot0(int Context);
};

class UnkType_110637c0
{
public:
    int Unk_110637c0(int Value);

    unsigned char unk_0[0x44];
    int unk_44;
    unsigned char unk_48[0x68 - 0x48];
    int unk_68;
    int unk_6c;
    unsigned char unk_70[0x78 - 0x70];
    UnkType_110637c0_Opener* unk_78;
    unsigned char unk_7c[0x84 - 0x7c];
    UnkType_110637c0_Source* unk_84;
    unsigned char unk_88[0xa4 - 0x88];
    int unk_a4;
    int unk_a8;
};

// UnkType_110637c0::Unk_110637c0
int UnkType_110637c0::Unk_110637c0(int Value)
{
    if ( unk_a4 == -1 )
    {
        unk_a4 = unk_78->Unk_1106d940(unk_68, Value);
        if ( unk_a4 == -1 )
        {
            return 0;
        }
    }
    if ( unk_44 != 0 && unk_a8 == -1 )
    {
        unk_a8 = unk_84->VirtualSlot0(unk_6c);
        if ( unk_a8 == -1 )
        {
            return 0;
        }
    }
    return 1;
}

// File offset 0x763820, VA 0x11063820: it returns 0 when the member at 0x70 is clear and the
// function at VA 0x1106e370 fails to fill it from the block at 0x4c, the record's word at 0x8 and
// the word at 0x20 of the object at 0x4, or when the member at 0x88 is clear, the word at 0x48 is
// set and the function at VA 0x1106de70 fails to fill it from the block at 0x4c; it returns 1
// otherwise. The class, method and member names are invented; the offsets and the addresses are the
// binary's.

struct UnkType_11063820_Record
{
    int unk_0;
    int unk_4;
    int unk_8;
};

struct UnkType_11063820_Owner
{
    unsigned char unk_0[0x20];
    int unk_20;
};

int Unk_1106e370(void** Object, void* Block, int Value, int Extra);

int Unk_1106de70(void** Object, void* Block);

class UnkType_11063820
{
public:
    int Unk_11063820(UnkType_11063820_Record* Record);

    int unk_0;
    UnkType_11063820_Owner* unk_4;
    unsigned char unk_8[0x48 - 0x8];
    int unk_48;
    unsigned char unk_4c[0x70 - 0x4c];
    void* unk_70;
    unsigned char unk_74[0x88 - 0x74];
    void* unk_88;
};

// UnkType_11063820::Unk_11063820
int UnkType_11063820::Unk_11063820(UnkType_11063820_Record* Record)
{
    if ( unk_70 == 0 && Unk_1106e370(&unk_70, unk_4c, Record->unk_8, unk_4->unk_20) != 0 )
    {
        return 0;
    }
    if ( unk_88 == 0 && unk_48 != 0 && Unk_1106de70(&unk_88, unk_4c) != 0 )
    {
        return 0;
    }
    return 1;
}

// File offset 0x763ff0, VA 0x11063ff0: it calls the method at VA 0x1106cdf0 on the object at 0x68
// and the method at VA 0x1106c8f0 on the object at 0x6c, each only when its pointer is set. The
// class, method and member names are invented; the offsets and the addresses are the binary's.

class UnkType_11063ff0_First
{
public:
    void Unk_1106cdf0();
};

class UnkType_11063ff0_Second
{
public:
    void Unk_1106c8f0();
};

class UnkType_11063ff0
{
public:
    void Unk_11063ff0();

    unsigned char unk_0[0x68];
    UnkType_11063ff0_First* unk_68;
    UnkType_11063ff0_Second* unk_6c;
};

// UnkType_11063ff0::Unk_11063ff0
void UnkType_11063ff0::Unk_11063ff0()
{
    if ( unk_68 != 0 )
    {
        unk_68->Unk_1106cdf0();
    }
    if ( unk_6c != 0 )
    {
        unk_6c->Unk_1106c8f0();
    }
}

// Thiscall method at VA 0x110640b0: returns 0 when the pointer at 0x70 is null, otherwise whether
// the thirteenth virtual method of that object returns 0. The class and method names are invented.

class UnkType_110640b0_70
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
    virtual int VirtualSlot12();
};

class UnkType_110640b0
{
public:
    int Unk_110640b0();

private:
    int unk_00[28];
    UnkType_110640b0_70* unk_70;
};

// UnkType_110640b0::Unk_110640b0
int UnkType_110640b0::Unk_110640b0()
{
    if ( unk_70 )
    {
        return unk_70->VirtualSlot12() == 0;
    }
    return 0;
}

// Thiscall method at VA 0x110640d0: returns 0 when the pointer at 0x74 is null, otherwise whether
// the thirteenth virtual method of that object returns 0. The class and method names are invented.

class UnkType_110640d0_74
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
    virtual int VirtualSlot12();
};

class UnkType_110640d0
{
public:
    int Unk_110640d0();

private:
    int unk_00[29];
    UnkType_110640d0_74* unk_74;
};

// UnkType_110640d0::Unk_110640d0
int UnkType_110640d0::Unk_110640d0()
{
    if ( unk_74 )
    {
        return unk_74->VirtualSlot12() == 0;
    }
    return 0;
}

// File offset 0x7640f0, VA 0x110640f0: it returns 1 when the thirteenth virtual method of the
// object at 0x78 and of each of the objects at 0x68 to 0x74 that are set all succeed; otherwise it
// returns whether that method succeeds on the object returned by its own tenth virtual method. The
// class and member names are invented; the offsets and the virtual slots are the binary's.

class UnkType_110640f0_Part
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
    virtual int VirtualSlot12();
};

class UnkType_110640f0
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
    virtual UnkType_110640f0_Part* VirtualSlot9();

    int Unk_110640f0();

    unsigned char unk_4[0x68 - 0x4];
    UnkType_110640f0_Part* unk_68;
    UnkType_110640f0_Part* unk_6c;
    UnkType_110640f0_Part* unk_70;
    UnkType_110640f0_Part* unk_74;
    UnkType_110640f0_Part* unk_78;
};

// UnkType_110640f0::Unk_110640f0
int UnkType_110640f0::Unk_110640f0()
{
    if ( ( unk_78->VirtualSlot12() == 0 ||
           ( unk_68 != 0 && unk_68->VirtualSlot12() == 0 ) ||
           ( unk_6c != 0 && unk_6c->VirtualSlot12() == 0 ) ||
           ( unk_70 != 0 && unk_70->VirtualSlot12() == 0 ) ||
           ( unk_74 != 0 && unk_74->VirtualSlot12() == 0 ) ) &&
         VirtualSlot9()->VirtualSlot12() == 0 )
    {
        return 0;
    }
    return 1;
}

// File offset 0x764170, VA 0x11064170: when the record at 0x4 is set and its first word equals the
// argument, it calls the method at VA 0x1106d330 on the object at 0x78 and the method at VA
// 0x1106de60 on the object at 0x88, each only when its pointer is set. The class, method and member
// names are invented; the offsets and the addresses are the binary's.

class UnkType_11064170_First
{
public:
    void Unk_1106d330();
};

class UnkType_11064170_Second
{
public:
    void Unk_1106de60();
};

class UnkType_11064170
{
public:
    void Unk_11064170(int Value);

    int unk_0;
    int* unk_4;
    unsigned char unk_8[0x78 - 0x8];
    UnkType_11064170_First* unk_78;
    unsigned char unk_7c[0x88 - 0x7c];
    UnkType_11064170_Second* unk_88;
};

// UnkType_11064170::Unk_11064170
void UnkType_11064170::Unk_11064170(int Value)
{
    if ( unk_4 != 0 && *unk_4 == Value )
    {
        if ( unk_78 != 0 )
        {
            unk_78->Unk_1106d330();
        }
        if ( unk_88 != 0 )
        {
            unk_88->Unk_1106de60();
        }
    }
}

// File offset 0x764200, VA 0x11064200: it returns 0 when the method at VA 0x11063820 rejects the
// record, when the method at VA 0x11063680 finds nothing for the record's word at 0x4, or when the
// method at VA 0x11063890 rejects the member at 0x4 of what was found. Otherwise it passes the word
// at 0x1c of the block at 0x10 of the object at 0x4 and the address of the record's word at 0x4 to
// the method at VA 0x1106e6b0 of the object at 0x70, and returns whether the method at VA
// 0x11063b30 accepts the record. The class, method and member names are invented; the offsets and
// the addresses are the binary's.

struct UnkType_11064200_Record
{
    int unk_0;
    int unk_4;
};

struct UnkType_11064200_Found
{
    int unk_0;
    int unk_4;
};

struct UnkType_11064200_Block
{
    unsigned char unk_0[0x1c];
    int unk_1c;
};

struct UnkType_11064200_Owner
{
    unsigned char unk_0[0x10];
    UnkType_11064200_Block unk_10;
};

class UnkType_11064200_Player
{
public:
    void Unk_1106e6b0(int Value, int* Key);
};

class UnkType_11064200
{
public:
    int Unk_11063820(UnkType_11064200_Record* Record);
    UnkType_11064200_Found* Unk_11063680(int Key);
    int Unk_11063890(int* Value);
    int Unk_11063b30(UnkType_11064200_Record* Record);
    int Unk_11064200(UnkType_11064200_Record* Record);

    int unk_0;
    UnkType_11064200_Owner* unk_4;
    unsigned char unk_8[0x70 - 0x8];
    UnkType_11064200_Player* unk_70;
};

// UnkType_11064200::Unk_11064200
int UnkType_11064200::Unk_11064200(UnkType_11064200_Record* Record)
{
    UnkType_11064200_Found* Found;
    UnkType_11064200_Block* Block;

    if ( Unk_11063820(Record) == 0 )
    {
        return 0;
    }
    Found = Unk_11063680(Record->unk_4);
    if ( Found == 0 )
    {
        return 0;
    }
    Block = &unk_4->unk_10;
    if ( Unk_11063890(&Found->unk_4) == 0 )
    {
        return 0;
    }
    unk_70->Unk_1106e6b0(Block->unk_1c, &Record->unk_4);
    return Unk_11063b30(Record) != 0;
}

// File offset 0x764310, VA 0x11064310: it has the stdcall function at VA 0x1105cb40 fill a
// four-word local from its argument, the method at VA 0x11056ce0 of the object returned by the
// function at VA 0x11056900 and the record at 0x4; it adds the record's word at 0x8 to the local's
// second word, raises it to at least 0xffa00000 and passes the local to the method at VA
// 0x11063c10. The class, method and member names are invented; the offsets and the addresses are
// the binary's.

struct UnkType_11064310_Record
{
    int unk_0;
    int unk_4;
    int unk_8;
};

struct UnkType_11064310_Block
{
    int unk_0;
    int unk_4;
    int unk_8;
    int unk_c;
};

class UnkType_11064310_Manager
{
public:
    int Unk_11056ce0();
};

UnkType_11064310_Manager* Unk_11056900();

void __stdcall Unk_1105cb40(int Value, UnkType_11064310_Block* Block, int Mode,
                            UnkType_11064310_Record* Record);

class UnkType_11064310
{
public:
    void Unk_11063c10(UnkType_11064310_Block* Block);
    void Unk_11064310(int Value);

    int unk_0;
    UnkType_11064310_Record* unk_4;
};

// UnkType_11064310::Unk_11064310
void UnkType_11064310::Unk_11064310(int Value)
{
    UnkType_11064310_Block Block;

    Unk_1105cb40(Value, &Block, Unk_11056900()->Unk_11056ce0(), unk_4);
    Block.unk_4 += unk_4->unk_8;
    if ( Block.unk_4 < (int)0xffa00000 )
    {
        Block.unk_4 = 0xffa00000;
    }
    Unk_11063c10(&Block);
}
