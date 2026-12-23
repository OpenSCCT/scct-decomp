// hk_ragdoll_constraint.cpp -- functions at file offsets 0x560050 to 0x560640.

// File offset 0x560050, VA 0x10e60050: it copies six 16-byte rows of Value into the object in a
// different order (rows 1-6 of Value go to rows 2, 5, 3, 6, 4 and 7 of the object), then the six
// ints after them. The class, structure, method and member names are invented; the offset and the
// bytes are the binary's.

struct UnkType_10e60050_Row
{
    float X;
    float Y;
    float Z;
    float W;

    UnkType_10e60050_Row& operator=(const UnkType_10e60050_Row& Other)
    {
        X = Other.X;
        Y = Other.Y;
        Z = Other.Z;
        W = Other.W;
        return *this;
    }
};

struct UnkType_10e60050_Value
{
    UnkType_10e60050_Row unk_0;
    UnkType_10e60050_Row unk_10;
    UnkType_10e60050_Row unk_20;
    UnkType_10e60050_Row unk_30;
    UnkType_10e60050_Row unk_40;
    UnkType_10e60050_Row unk_50;
    UnkType_10e60050_Row unk_60;
    int unk_70;
    int unk_74;
    int unk_78;
    int unk_7c;
    int unk_80;
    int unk_84;
};

class UnkType_10e60050
{
public:
    UnkType_10e60050_Row unk_0;
    UnkType_10e60050_Row unk_10;
    UnkType_10e60050_Row unk_20;
    UnkType_10e60050_Row unk_30;
    UnkType_10e60050_Row unk_40;
    UnkType_10e60050_Row unk_50;
    UnkType_10e60050_Row unk_60;
    UnkType_10e60050_Row unk_70;
    int unk_80;
    int unk_84;
    int unk_88;
    int unk_8c;
    int unk_90;
    int unk_94;

    void Unk_10e60050(const UnkType_10e60050_Value& Value);
};

// UnkType_10e60050::Unk_10e60050
void UnkType_10e60050::Unk_10e60050(const UnkType_10e60050_Value& Value)
{
    unk_20 = Value.unk_10;
    unk_50 = Value.unk_20;
    unk_40 = Value.unk_50;
    unk_70 = Value.unk_60;
    unk_30 = Value.unk_30;
    unk_60 = Value.unk_40;
    unk_80 = Value.unk_70;
    unk_84 = Value.unk_74;
    unk_88 = Value.unk_78;
    unk_8c = Value.unk_7c;
    unk_90 = Value.unk_80;
    unk_94 = Value.unk_84;
}

// Thiscall method at VA 0x10e60260: stores the value it is given at 0x94. When the object has an
// owner (member at 0x14), the owner is told through its fourth virtual method before the change and
// its third virtual method after it, each time with a 16-byte record the object fills through its
// eleventh virtual method. The class and method names are invented.

struct UnkType_10e60260_Record
{
    int unk_00[4];
};

class UnkType_10e60260;

class UnkType_10e60260_Owner
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2(UnkType_10e60260* Item, UnkType_10e60260_Record* Record);
    virtual void VirtualSlot3(UnkType_10e60260* Item, UnkType_10e60260_Record* Record);
};

class UnkType_10e60260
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
    virtual void VirtualSlot10(UnkType_10e60260_Record* Record);

    void Unk_10e60260(int Value);

private:
    int unk_04[4];
    UnkType_10e60260_Owner* unk_14;
    int unk_18[31];
    int unk_94;
};

// UnkType_10e60260::Unk_10e60260
void UnkType_10e60260::Unk_10e60260(int Value)
{
    UnkType_10e60260_Record Record;
    if ( unk_14 )
    {
        VirtualSlot10(&Record);
        unk_14->VirtualSlot3(this, &Record);
        unk_94 = Value;
        VirtualSlot10(&Record);
        unk_14->VirtualSlot2(this, &Record);
    }
    else
    {
        unk_94 = Value;
    }
}

// Thiscall method at VA 0x10e60640: passes its argument to the method at VA 0x10e6d000, then to the
// method at VA 0x10e60050, both on the same object. The class and method names are invented.

class UnkType_10e60640
{
public:
    void Unk_10e6d000(int Value);
    void Unk_10e60050(int Value);
    void Unk_10e60640(int Value);
};

// UnkType_10e60640::Unk_10e60640
void UnkType_10e60640::Unk_10e60640(int Value)
{
    Unk_10e6d000(Value);
    Unk_10e60050(Value);
}
