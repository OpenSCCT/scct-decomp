// versus_internet_link_actor_link.cpp -- AActor's constructor, linked in as context
//
// Never a unit of its own. The body follows the unit initialize-aactor (0x92100).
#include "versus_core_natives.h"

class AActor : public UObject {
public:
    struct FPair {
        INT A, B;

        FPair() : A(0), B(0) {}
    };

    BYTE  unk_28[0xa0];
    FLOAT unk_c8;
    BYTE  unk_cc[0x8];
    INT   unk_d4;
    BYTE  unk_d8[0x34];
    FPair unk_10c[4];
    BYTE  unk_12c[0x1bc];
    DWORD Flags;
    BYTE  unk_2ec[0xc];

    AActor();
};

__declspec(noinline) AActor::AActor() : unk_c8(1.0f), unk_d4(0)
{
    Flags &= ~1;
}
