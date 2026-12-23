// replay_log.cpp -- functions at file offsets 0x4fa820 to 0x4fb5e0.

// Function at VA 0x10dfa820: writes the six words at 0x04 to 0x18 of its second argument to the
// stream that is its first (method at VA 0x10d9e850). The function, class and member names are
// invented; the offsets and the addresses are the binary's.

class UnkType_10dfa820_Writer
{
public:
    void Unk_10d9e810(unsigned short Value);
    void Unk_10d9e850(int Value);
};

class UnkType_10dfa820_Object
{
public:
    unsigned char unk_00[0x04];
    int unk_04;
    int unk_08;
    int unk_0c;
    int unk_10;
    int unk_14;
    int unk_18;
};

// Unk_10dfa820
void Unk_10dfa820(UnkType_10dfa820_Writer* Writer, const UnkType_10dfa820_Object* Object)
{
    Writer->Unk_10d9e850(Object->unk_04);
    Writer->Unk_10d9e850(Object->unk_08);
    Writer->Unk_10d9e850(Object->unk_0c);
    Writer->Unk_10d9e850(Object->unk_10);
    Writer->Unk_10d9e850(Object->unk_14);
    Writer->Unk_10d9e850(Object->unk_18);
}

// Function at VA 0x10dfa870: reads the six words at 0x04 to 0x18 of its second argument from the
// stream that is its first (method at VA 0x10d9df90). The function, class and member names are
// invented; the offsets and the addresses are the binary's.

class UnkType_10dfa870_Reader
{
public:
    void Unk_10d9dd50(unsigned short* Value);
    void Unk_10d9df90(int* Value);
};

class UnkType_10dfa870_Object
{
public:
    unsigned char unk_00[0x04];
    int unk_04;
    int unk_08;
    int unk_0c;
    int unk_10;
    int unk_14;
    int unk_18;
};

// Unk_10dfa870
void Unk_10dfa870(UnkType_10dfa870_Reader* Reader, UnkType_10dfa870_Object* Object)
{
    Reader->Unk_10d9df90(&Object->unk_04);
    Reader->Unk_10d9df90(&Object->unk_08);
    Reader->Unk_10d9df90(&Object->unk_0c);
    Reader->Unk_10d9df90(&Object->unk_10);
    Reader->Unk_10d9df90(&Object->unk_14);
    Reader->Unk_10d9df90(&Object->unk_18);
}

// Method at VA 0x10dfad50: fills a local object from the member at 0x14 (function at VA
// 0x10dfb5e0), passes it to virtual slot 2, and stores at 0x228 the result of the method at VA
// 0x10dcddb0 called on the object the local's method at VA 0x10d9d680 returns. The class, method
// and member names are invented; the offsets, slot and addresses are the binary's.

class UnkType_10dfad50_Result
{
public:
    int Unk_10dcddb0();
};

class UnkType_10dfad50_Local
{
public:
    UnkType_10dfad50_Local();
    ~UnkType_10dfad50_Local();
    UnkType_10dfad50_Result* Unk_10d9d680();

    unsigned char unk_00[0x30];
};

class UnkType_10dfad50
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2(UnkType_10dfad50_Local* Local);

    void Unk_10dfad50();

    unsigned char unk_04[0x10];
    int unk_14;
    unsigned char unk_18[0x210];
    int unk_228;
};

void Unk_10dfb5e0(UnkType_10dfad50_Local* Local, int* Source);

// UnkType_10dfad50::Unk_10dfad50
void UnkType_10dfad50::Unk_10dfad50()
{
    UnkType_10dfad50_Local Local;
    Unk_10dfb5e0(&Local, &unk_14);
    VirtualSlot2(&Local);
    unk_228 = Local.Unk_10d9d680()->Unk_10dcddb0();
}

// Method at VA 0x10dfae70: when the handle at 0x10 is set, fills a local object from the member at
// 0x14 (function at VA 0x10dfb5e0), passes it to virtual slot 2, and returns whether virtual slot 4
// of the handle, called with 0, the word at 0x228 and the result of the method at VA 0x10dcdda0 on
// the local's 0x10d9d680 result, returns that word. The class, method and member names are
// invented; the offsets, slots and addresses are the binary's.

class UnkType_10dfae70_Result
{
public:
    int Unk_10dcdda0();
};

class UnkType_10dfae70_Local
{
public:
    UnkType_10dfae70_Local();
    ~UnkType_10dfae70_Local();
    UnkType_10dfae70_Result* Unk_10d9d680();

    unsigned char unk_00[0x30];
};

class UnkType_10dfae70_Device
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual int VirtualSlot4(int Arg0, int Arg1, int Arg2);
};

class UnkType_10dfae70
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2(UnkType_10dfae70_Local* Local);

    bool Unk_10dfae70();

    unsigned char unk_04[0x0c];
    UnkType_10dfae70_Device* unk_10;
    int unk_14;
    unsigned char unk_18[0x210];
    int unk_228;
};

void Unk_10dfb5e0(UnkType_10dfae70_Local* Local, int* Source);

// UnkType_10dfae70::Unk_10dfae70
bool UnkType_10dfae70::Unk_10dfae70()
{
    if ( !unk_10 )
    {
        return false;
    }
    UnkType_10dfae70_Local Local;
    Unk_10dfb5e0(&Local, &unk_14);
    VirtualSlot2(&Local);
    return unk_10->VirtualSlot4(0, unk_228, Local.Unk_10d9d680()->Unk_10dcdda0()) == unk_228;
}

// Method at VA 0x10dfb240: releases the handle at 0x10 through virtual slot 3 of the object at 0x0c
// (after the method at VA 0x10dfae70 when the method at VA 0x10dfac70 says so), opens a new one
// with its argument through slot 1, clears 0x230 and 0x234 on success and returns whether it
// succeeded. The class, method and member names are invented; the offsets, slots and addresses are
// the binary's.

class UnkType_10dfb240_Device
{
public:
    virtual void VirtualSlot0();
    virtual int VirtualSlot1(int Arg);
    virtual void VirtualSlot2();
    virtual void VirtualSlot3(int Handle);
};

class UnkType_10dfb240
{
public:
    bool Unk_10dfb240(int Arg);
    bool Unk_10dfac70();
    void Unk_10dfae70();

    unsigned char unk_00[0x0c];
    UnkType_10dfb240_Device* unk_0c;
    int unk_10;
    unsigned char unk_14[0x21c];
    int unk_230;
    int unk_234;
};

// UnkType_10dfb240::Unk_10dfb240
bool UnkType_10dfb240::Unk_10dfb240(int Arg)
{
    if ( unk_10 )
    {
        if ( Unk_10dfac70() )
        {
            Unk_10dfae70();
        }
        unk_0c->VirtualSlot3(unk_10);
        unk_10 = 0;
    }
    unk_10 = unk_0c->VirtualSlot1(Arg);
    if ( unk_10 )
    {
        unk_230 = 0;
        unk_234 = 0;
    }
    return unk_10 != 0;
}

// Function at VA 0x10dfb400: writes the three words at 0x04 to 0x0c of its second argument to the
// stream that is its first (method at VA 0x10d9e850). The function, class and member names are
// invented; the offsets and the addresses are the binary's.

class UnkType_10dfb400_Writer
{
public:
    void Unk_10d9e810(unsigned short Value);
    void Unk_10d9e850(int Value);
};

class UnkType_10dfb400_Object
{
public:
    unsigned char unk_00[0x04];
    int unk_04;
    int unk_08;
    int unk_0c;
};

// Unk_10dfb400
void Unk_10dfb400(UnkType_10dfb400_Writer* Writer, const UnkType_10dfb400_Object* Object)
{
    Writer->Unk_10d9e850(Object->unk_04);
    Writer->Unk_10d9e850(Object->unk_08);
    Writer->Unk_10d9e850(Object->unk_0c);
}

// Function at VA 0x10dfb430: reads the three words at 0x04 to 0x0c of its second argument from the
// stream that is its first (method at VA 0x10d9df90). The function, class and member names are
// invented; the offsets and the addresses are the binary's.

class UnkType_10dfb430_Reader
{
public:
    void Unk_10d9dd50(unsigned short* Value);
    void Unk_10d9df90(int* Value);
};

class UnkType_10dfb430_Object
{
public:
    unsigned char unk_00[0x04];
    int unk_04;
    int unk_08;
    int unk_0c;
};

// Unk_10dfb430
void Unk_10dfb430(UnkType_10dfb430_Reader* Reader, UnkType_10dfb430_Object* Object)
{
    Reader->Unk_10d9df90(&Object->unk_04);
    Reader->Unk_10d9df90(&Object->unk_08);
    Reader->Unk_10d9df90(&Object->unk_0c);
}

// Function at VA 0x10dfb5e0: writes a record to a stream: the 128 bytes at 0x04 and the 128 at 0x84
// (method at VA 0x10d9e7f0 for each byte), the word at 0x104 (method at VA 0x10d9e850), the 256
// bytes at 0x108, then the words at 0x208, 0x20c and 0x210. The function, class and member names
// are invented; the offsets, the counts and the addresses are the binary's.

class UnkType_10dfb5e0_Writer
{
public:
    void Unk_10d9e7f0(unsigned char Value);
    void Unk_10d9e850(int Value);
};

class UnkType_10dfb5e0_Record
{
public:
    int unk_00;
    unsigned char unk_04[128];
    unsigned char unk_84[128];
    int unk_104;
    unsigned char unk_108[256];
    int unk_208;
    int unk_20c;
    int unk_210;
};

// Unk_10dfb5e0
void Unk_10dfb5e0(UnkType_10dfb5e0_Writer* Writer, const UnkType_10dfb5e0_Record* Record)
{
    unsigned int i;
    for ( i = 0; i < 128; i++ )
    {
        Writer->Unk_10d9e7f0(Record->unk_04[i]);
    }
    for ( i = 0; i < 128; i++ )
    {
        Writer->Unk_10d9e7f0(Record->unk_84[i]);
    }
    Writer->Unk_10d9e850(Record->unk_104);
    for ( i = 0; i < 256; i++ )
    {
        Writer->Unk_10d9e7f0(Record->unk_108[i]);
    }
    Writer->Unk_10d9e850(Record->unk_208);
    Writer->Unk_10d9e850(Record->unk_20c);
    Writer->Unk_10d9e850(Record->unk_210);
}
