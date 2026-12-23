// stream_decoder.cpp -- functions at file offsets 0x76f8b0 to 0x76f910.

// File offset 0x76f8b0, VA 0x1106f8b0: a constructor: it runs the base constructor at VA
// 0x1105ee30, installs the vtable at VA 0x11176f10 and zeroes the word at 0x20. The class names are
// invented; the offset and the addresses are the binary's.

class UnkType_1105ee30
{
public:
    UnkType_1105ee30();
    virtual ~UnkType_1105ee30();
};

class UnkType_1106f8b0 : public UnkType_1105ee30
{
public:
    UnkType_1106f8b0();
    virtual ~UnkType_1106f8b0();

    unsigned char unk_4[0x20 - 0x4];
    int unk_20;
};

// UnkType_1106f8b0::UnkType_1106f8b0
UnkType_1106f8b0::UnkType_1106f8b0()
{
    unk_20 = 0;
}

// File offset 0x76f910, VA 0x1106f910: Given a pointer to an object pointer, it deletes the object
// through its virtual destructor (vtable slot 16, called with the deleting flag 1) when the pointer
// is set, and clears the pointer. It has no this pointer. The class and function names are
// invented; the offset and the slot are the binary's.

class UnkType_1106f910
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
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual ~UnkType_1106f910();
};

// Unk_1106f910
void Unk_1106f910(UnkType_1106f910** Object)
{
    if ( *Object != 0 )
    {
        delete *Object;
        *Object = 0;
    }
}
