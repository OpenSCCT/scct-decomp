// versus_udp_link_constructor.cpp -- starting an IpDrv.UdpLink
#include "versus_udp_link.h"

// The configuration files.
class FConfigCache {
public:
    virtual UBOOL GetBool(const TCHAR *Section, INT unk_1, const TCHAR *Key, UBOOL &Value,
                          const TCHAR *Filename = 0) = 0;
};

extern FConfigCache *GConfig;
// AUdpLink::AUdpLink
AUdpLink::AUdpLink()
{
    UBOOL bAnonymous;
    GConfig->GetBool(L"URL", 0, L"debugUseAnonymousPlateform", bAnonymous);
    debugUseAnonymousPlateform = bAnonymous;
}

// Scaffolding for the link, not part of the unit.
void *operator new(unsigned int Size);
void Escape(void *Address);

void Driver_UdpLinkConstructor()
{
    Escape(new AUdpLink);
    Escape(new AUdpLink);
}
