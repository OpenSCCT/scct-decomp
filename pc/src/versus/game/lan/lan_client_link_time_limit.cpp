// lan_client_link_time_limit.cpp -- SBase.SLANClientLink getTimeLimit script native
#include "../../build.h"
#include "../../../unreal_types.h"
#include "../../core/output_device.h"
#include "../../object/object.h"
#include "slan_links.h"
#include "../../script/frame.h"


// One 0xa8-byte entry of the table the global at image offset 0x39cf4c points to; only the
// value this native returns is identified.
struct UnkType_39CF4C {
    BYTE unk_0[0x8];
    INT unk_8;
    BYTE unk_c[0x9c];
};
extern UnkType_39CF4C *unk_39cf4c;

#define P_GET_INT(Var) INT Var = 0; Stack.Step(Stack.Object, &Var)
#define P_FINISH Stack.Code++

// ASLANClientLink::execgetTimeLimit
void ASLANClientLink::execgetTimeLimit(FFrame &Stack, void *const Result)
{
    P_GET_INT(Index);
    P_FINISH;
    if (Index < NbServers)
        *(INT *)Result = unk_39cf4c[Index].unk_8;
    else
        *(INT *)Result = 0;
}
