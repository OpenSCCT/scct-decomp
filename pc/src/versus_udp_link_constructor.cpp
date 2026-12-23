// versus_udp_link_constructor.cpp -- starting an IpDrv.UdpLink
#include "versus_udp_link.h"
#include "versus_core_config_cache.h"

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
