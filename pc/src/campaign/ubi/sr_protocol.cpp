// sr_protocol.cpp -- functions at file offsets 0x732730 to 0x7350c0.

// File offset 0x732730, VA 0x11032730: it calls the methods at VA 0x11032db0 and VA 0x11032840 on
// this and returns true. The class and method names are invented; the offset and the addresses are
// the binary's.

class UnkType_11032730
{
public:
    bool Unk_11032730();
    void Unk_11032db0();
    void Unk_11032840();
};

// UnkType_11032730::Unk_11032730
bool UnkType_11032730::Unk_11032730()
{
    Unk_11032db0();
    Unk_11032840();
    return true;
}

// File offset 0x733cd0, VA 0x11033cd0: it calls the method at VA 0x11033f50, sets the byte at 0x1d4
// and calls the method at VA 0x11033e60. The class, method and member names are invented; the
// offset and the addresses are the binary's.

class UnkType_11033cd0
{
public:
    void Unk_11033cd0();
    void Unk_11033f50();
    void Unk_11033e60();

    unsigned char unk_0[0x1d4];
    bool unk_1d4;
};

// UnkType_11033cd0::Unk_11033cd0
void UnkType_11033cd0::Unk_11033cd0()
{
    Unk_11033f50();
    unk_1d4 = true;
    Unk_11033e60();
}

// File offset 0x7350c0, VA 0x110350c0: it deletes the object at 0x0 through its virtual destructor
// when it is set, then stores its argument there and zeroes the words at 0x4 and 0x8. The class,
// method and member names are invented; the offsets are the binary's.

class UnkType_110350c0_Object
{
public:
    virtual ~UnkType_110350c0_Object();
};

class UnkType_110350c0
{
public:
    void Unk_110350c0(UnkType_110350c0_Object* Object);

    UnkType_110350c0_Object* unk_0;
    int unk_4;
    int unk_8;
};

// UnkType_110350c0::Unk_110350c0
void UnkType_110350c0::Unk_110350c0(UnkType_110350c0_Object* Object)
{
    if ( unk_0 != 0 )
    {
        delete unk_0;
    }
    unk_4 = 0;
    unk_0 = Object;
    unk_8 = 0;
}
