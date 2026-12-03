// campaign_small_property_accessors.cpp -- constant getters and field accessors

class UnkType_109cd230
{
public:
    void* Unk_109cd230(int First, int Second);
};

void* UnkType_109cd230::Unk_109cd230(int First, int Second)
{
    return reinterpret_cast<void*>(0x110b7b38);
}

class UnkType_10cd79f0
{
public:
    unsigned char Unknown00[0x1c];
    unsigned int Flags;

    void Unk_10cd79f0();
};

void UnkType_10cd79f0::Unk_10cd79f0()
{
    Flags |= 0x20000000;
}

class UnkType_10d9f080
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2(int Value);
    void Unk_10d9f080();
};

void UnkType_10d9f080::Unk_10d9f080()
{
    VirtualSlot2(0);
}

class UnkType_10d9f0b0
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2(int Value);
    void Unk_10d9f0b0();
};

void UnkType_10d9f0b0::Unk_10d9f0b0()
{
    VirtualSlot2(1);
}
