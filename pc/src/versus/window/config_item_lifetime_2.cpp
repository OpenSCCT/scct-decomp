// config_item_lifetime_2.cpp -- 0x6260, 0x62d0. Names are neutral: no label identifies them.
#include "../build.h"
#include "../core/containers.h"
#include "../object/property_record.h"

// UnnamedRecord_6200::~UnnamedRecord_6200
UnnamedRecord_6200::~UnnamedRecord_6200()
{
}

struct UnnamedMember_5b50
{
    BYTE unk_0[0x3c];
    ~UnnamedMember_5b50();
};

struct UnnamedOwner_62d0
{
    UnnamedMember_5b50 Head;       // +0x00
    UnnamedRecord_6200 Record;     // +0x3c
    // implicit destructor.
};

// Scaffolding for the link, not part of the unit.
inline void* operator new(unsigned int, void* Mem) { return Mem; }
void Driver_6200(UnnamedRecord_6200* Object)
{
    Object->~UnnamedRecord_6200();
}
UnnamedRecord_6200* Driver_6260(void* Mem, const UnnamedRecord_6200* Src)
{
    return new(Mem) UnnamedRecord_6200(*Src);
}
void Driver_62d0(UnnamedOwner_62d0* Object)
{
    Object->~UnnamedOwner_62d0();
}
