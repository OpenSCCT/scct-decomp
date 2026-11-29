// versus_mgm_object_factories.cpp -- heap creation of default-constructed MGM objects

#include "versus_mgm_allocator.h"

// An eight-byte MGM object. Only its size and its default constructor are known.
class MgmObject_2b75c0 {
public:
    MgmObject_2b75c0();

private:
    DWORD unk_00;
    DWORD unk_04;
};

// A 24-byte MGM object. Only its size and its default constructor are known.
class MgmObject_2a2920 {
public:
    MgmObject_2a2920();

private:
    DWORD unk_00;
    DWORD unk_04;
    DWORD unk_08;
    DWORD unk_0c;
    DWORD unk_10;
    DWORD unk_14;
};

// CreateMgmObject_2a2610: allocates an eight-byte object from the MGM heap and constructs it.
MgmObject_2b75c0 *CreateMgmObject_2a2610()
{
    return new MgmObject_2b75c0;
}

// CreateMgmObject_2a29c0: allocates a 24-byte object from the MGM heap and constructs it.
MgmObject_2a2920 *CreateMgmObject_2a29c0()
{
    return new MgmObject_2a2920;
}
