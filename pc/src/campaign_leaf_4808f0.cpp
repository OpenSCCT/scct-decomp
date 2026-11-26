// campaign_leaf_4808f0.cpp -- thiscall method at VA 0x10d808f0 that does not use this. It picks
// the handler slot of the id returned by 0x10d98f30 (0x1131b1ec for id 0, else that entry of the
// array at 0x1131b1e8) and, when the slot holds a handler, passes the 4-byte key it was given to
// the handler's fourth virtual method. The class, method and parameter names are invented.

#include "campaign_global_1131b1e8.h"
#include "campaign_global_1131b1ec.h"

struct UnkType_1131b1ec_Key
{
    UnkType_1131b1ec_Key(const UnkType_1131b1ec_Key& Other) : unk_0(Other.unk_0) {}

    int unk_0;
};

class UnkType_1131b1ec
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3(UnkType_1131b1ec_Key Key);
};

unsigned int Unk_10d98f30();

class UnkType_10d808f0
{
public:
    void Unk_10d808f0(UnkType_1131b1ec_Key Key);

    UnkType_1131b1ec** GetSlot()
    {
        unsigned int Id = Unk_10d98f30();
        return Id == 0 ? (UnkType_1131b1ec**)&GUnk_1131b1ec
                       : (UnkType_1131b1ec**)&GUnk_1131b1e8[Id];
    }
};

// UnkType_10d808f0::Unk_10d808f0
void UnkType_10d808f0::Unk_10d808f0(UnkType_1131b1ec_Key Key)
{
    if ( *GetSlot() )
    {
        ( *GetSlot() )->VirtualSlot3(Key);
    }
}
