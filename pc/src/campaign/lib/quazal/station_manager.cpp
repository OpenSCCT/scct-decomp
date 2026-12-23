// station_manager.cpp -- functions at file offsets 0x4b17d0 to 0x4b1a90.

// File offset 0x4b17d0, VA 0x10db17d0: the virtual destructor destroys the member at offset 0x10
// (destructor at 0x10d8edb0) and then runs the base destructor at 0x10dae3c0. The class and member
// names are invented; the offset and the bytes are the binary's.

class UnkType_10db17d0_Base
{
public:
    unsigned char unk_4[0xc];

    virtual ~UnkType_10db17d0_Base();
};

class UnkType_10db17d0_Member
{
public:
    int unk_0;

    ~UnkType_10db17d0_Member();
};

class UnkType_10db17d0 : public UnkType_10db17d0_Base
{
public:
    UnkType_10db17d0_Member unk_10;

    virtual ~UnkType_10db17d0();
};

// UnkType_10db17d0::~UnkType_10db17d0
UnkType_10db17d0::~UnkType_10db17d0()
{
}

// File offset 0x4b1a90, VA 0x10db1a90: it returns the int at offset 0 when the method at 0x10d80480
// returns true, and 0 otherwise. The class, method and member names are invented; the offset and
// the bytes are the binary's.

class UnkType_10db1a90
{
public:
    int unk_0;

    bool Unk_10d80480();
    int Unk_10db1a90();
};

// UnkType_10db1a90::Unk_10db1a90
int UnkType_10db1a90::Unk_10db1a90()
{
    if ( !Unk_10d80480() )
    {
        return 0;
    }
    return unk_0;
}
