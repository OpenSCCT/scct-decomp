// level_info_address_url.cpp -- ALevelInfo::execGetAddressURL (Versus)
//
// The native's name comes from the Engine registration table, member offsets from its bytes.

#include "../build.h"
#include "../../unreal_types.h"
#include "../lib/crt/kept_text.h"
#include "../core/containers.h"
#include "../engine/url.h"

#define RESULT_DECL void *const Result

struct FFrame {
    void *VTable;
    void *Node;
    void *Object;
    BYTE *Code;
};

#define P_FINISH Stack.Code++

class ULevel {
public:
    BYTE unk_0[0xf4];
    FURL URL;                               // +0xf4
};

class ALevelInfo {
public:
    BYTE unk_0[0x1a4];
    ULevel *XLevel;                         // +0x1a4

    void execGetAddressURL(FFrame &Stack, RESULT_DECL);
};

// ALevelInfo::execGetAddressURL
void ALevelInfo::execGetAddressURL(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    *(FString *)Result = FString::Printf(AddressUrlFormat, *XLevel->URL.Host, XLevel->URL.Port);
}
