// tcp_link_destructor.cpp -- the destructor of IpDrv.TcpLink
#include "../build.h"
#include "ipdrv_classes.h"
#include "../core/memory_operators.h"
#include "../object/object_destroy.h"

// IpDrv.TcpLink: 0x330 bytes
class ATcpLink : public AInternetLink {
public:
    virtual ~ATcpLink();

    BYTE         unk_314[0x10];
    TArray<BYTE> SendFIFO;          // +0x324
};

// ATcpLink::~ATcpLink
ATcpLink::~ATcpLink()
{
    ConditionalDestroy();
}
