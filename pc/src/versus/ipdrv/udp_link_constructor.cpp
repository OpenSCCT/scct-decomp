// udp_link_constructor.cpp -- starting an IpDrv.UdpLink
#include "udp_link.h"
#include "../core/config_cache.h"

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
