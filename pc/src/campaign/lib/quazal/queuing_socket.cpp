// queuing_socket.cpp -- functions at file offsets 0x4e54a0 to 0x4e5500.

#include "queuing_socket_member.h"

// Constructor at VA 0x10de54a0: constructs its base (VA 0x10de62b0) from its second argument and
// the member at 0xa4 (VA 0x10dad2c0), stores the first argument at 0x9c, clears the bytes at 0xa0
// and 0xa1, sets 0x124 to 1, and stores at 0x98 and 0x94 two results of the method at VA 0x10de60c0
// on the object at 0x9c. The class, member and parameter names are invented; the offsets and the
// addresses are the binary's.

class UnkType_10de54a0_Source
{
public:
    int Unk_10de60c0();
};

class UnkType_10de54a0_Base
{
public:
    UnkType_10de54a0_Base(int Arg);

    unsigned char unk_00[0x94];
};

class UnkType_10de54a0_Member
{
public:
    UnkType_10de54a0_Member();

    int unk_00[0x20];
};

class UnkType_10de54a0 : public UnkType_10de54a0_Base
{
public:
    UnkType_10de54a0(UnkType_10de54a0_Source* Source, int Arg);

    int unk_94;
    int unk_98;
    UnkType_10de54a0_Source* unk_9c;
    bool unk_a0;
    bool unk_a1;
    UnkType_10de54a0_Member unk_a4;
    int unk_124;
};

// UnkType_10de54a0::UnkType_10de54a0
UnkType_10de54a0::UnkType_10de54a0(UnkType_10de54a0_Source* Source, int Arg)
    : UnkType_10de54a0_Base(Arg)
{
    unk_a0 = false;
    unk_a1 = false;
    unk_9c = Source;
    unk_124 = 1;
    unk_98 = unk_9c->Unk_10de60c0();
    unk_94 = unk_9c->Unk_10de60c0();
}

// Destructor at VA 0x10de5500: calls the method at VA 0x10de6310, then for each of the pointers at
// 0x98 and 0x94 that is set, deletes the object at its 0x1c and hands it to the method at VA
// 0x10de6170 of the object at 0x9c; then destroys the member at 0xa4 (VA 0x10dacf90) and the base
// (VA 0x10de6450). The class and member names are invented; the offsets and the addresses are the
// binary's.

class UnkType_10de5500_Owned
{
public:
    virtual ~UnkType_10de5500_Owned();
};

class UnkType_10de5500_Item
{
public:
    unsigned char unk_00[0x1c];
    UnkType_10de5500_Owned* unk_1c;
};

class UnkType_10de5500_Pool
{
public:
    void Unk_10de6170(UnkType_10de5500_Item* Item);
};

class UnkType_10de5500_Base
{
public:
    ~UnkType_10de5500_Base();

    int unk_00[0x25];
};

class UnkType_10de5500 : public UnkType_10de5500_Base
{
public:
    ~UnkType_10de5500();
    void Unk_10de6310();

    UnkType_10de5500_Item* unk_94;
    UnkType_10de5500_Item* unk_98;
    UnkType_10de5500_Pool* unk_9c;
    bool unk_a0;
    bool unk_a1;
    UnkType_10de5500_Member unk_a4;
    int unk_124;
};

// UnkType_10de5500::~UnkType_10de5500
UnkType_10de5500::~UnkType_10de5500()
{
    Unk_10de6310();
    UnkType_10de5500_Item* Second = unk_98;
    if ( Second )
    {
        delete Second->unk_1c;
        unk_9c->Unk_10de6170(Second);
    }
    UnkType_10de5500_Item* First = unk_94;
    if ( First )
    {
        delete First->unk_1c;
        unk_9c->Unk_10de6170(First);
    }
}
