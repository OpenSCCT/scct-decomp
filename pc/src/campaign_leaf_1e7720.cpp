// campaign_leaf_1e7720.cpp -- method at VA 0x10ae7720: unless the value at 0xc is set, when the
// global at VA 0x1122377c is set and Time is at least the global at VA 0x11223780, sends the free
// function at VA 0x1095e000 event 1 with Time times the global at VA 0x1122378c and the location of
// the actor at 0x2b4 of the object the method at VA 0x10a45af0 returns (when its count at 0x420 is
// positive); then stores the global at VA 0x11223784 at 0xc. Its second argument is not read. The
// class, member, method and parameter names are invented; the offsets, the constants and the
// addresses are the binary's.

#include "unreal_math.h"
#include "campaign_global_1122377c.h"
#include "campaign_global_11223780.h"
#include "campaign_global_11223784.h"
#include "campaign_global_1122378c.h"

class UnkType_10ae7720_Event
{
public:
    INT unk_0;
    FLOAT unk_4;
    INT unk_8;
    FLOAT unk_c;
    FLOAT unk_10;
    FLOAT unk_14;
};

void Unk_1095e000(INT Kind, UnkType_10ae7720_Event* Event);

class UnkType_10ae7720_Actor
{
public:
    char unk_0[0xe8];
    FVector unk_e8;
    char unk_f4[0x420 - 0xf4];
    INT unk_420;
};

class UnkType_10ae7720_View
{
public:
    char unk_0[0x2b4];
    UnkType_10ae7720_Actor* unk_2b4;
};

class UnkType_10ae7720_Player
{
public:
    UnkType_10ae7720_View* Unk_10a45af0();
};

class UnkType_10ae7720_Client
{
public:
    char unk_0[0x64];
    UnkType_10ae7720_Player* unk_64;
};

class UnkType_10ae7720_Viewport
{
public:
    char unk_0[0x2c];
    UnkType_10ae7720_Client** unk_2c;
};

class UnkType_10ae7720_Engine
{
public:
    char unk_0[0x44];
    UnkType_10ae7720_Viewport* unk_44;
};

class UnkType_10ae7720
{
public:
    void Unk_10ae7720(unsigned int Time, INT Unused);

private:
    char unk_0[0xc];
    INT unk_c;
    char unk_10[0x18 - 0x10];
    UnkType_10ae7720_Engine* unk_18;
};

// UnkType_10ae7720::Unk_10ae7720
void UnkType_10ae7720::Unk_10ae7720(unsigned int Time, INT Unused)
{
    if ( unk_c )
    {
        return;
    }
    if ( GUnk_1122377c && Time >= GUnk_11223780 )
    {
        UnkType_10ae7720_Actor* Actor = unk_18->unk_44->unk_2c[0]->unk_64->Unk_10a45af0()->unk_2b4;

        if ( Actor && Actor->unk_420 > 0 )
        {
            UnkType_10ae7720_Event Event;

            Event.unk_4 = Time * GUnk_1122378c;
            Event.unk_8 = 0;
            Event.unk_c = Actor->unk_e8.X;
            Event.unk_10 = Actor->unk_e8.Y;
            Event.unk_14 = Actor->unk_e8.Z;
            Unk_1095e000(1, &Event);
        }
    }
    unk_c = GUnk_11223784;
}
