// level_info_address_url.cpp -- ALevelInfo::execGetAddressURL (Versus)
//
// The native's name comes from the Engine registration table, member offsets from its bytes.

#include "../build.h"
#include "../../unreal_types.h"
#include "../lib/crt/kept_text.h"
#include "../core/containers.h"
#include "../engine/url.h"
#include "../actor/info.h"
#include "../script/frame.h"


#define P_FINISH Stack.Code++

class ULevel {
public:
    BYTE unk_0[0xf4];
    FURL URL;                               // +0xf4
};

// ALevelInfo::execGetAddressURL
void ALevelInfo::execGetAddressURL(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    *(FString *)Result = FString::Printf(AddressUrlFormat, *XLevel->URL.Host, XLevel->URL.Port);
}
