// versus_tcp_link_destructor.cpp -- the destructor of IpDrv.TcpLink
#include "versus_build.h"
#include "versus_ipdrv_classes.h"
#include "versus_memory_operators.h"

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
