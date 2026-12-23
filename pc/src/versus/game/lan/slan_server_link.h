// slan_server_link.h -- SLANServerLink as the Versus executable builds it
#ifndef VERSUS_GAME_LAN_SLAN_SERVER_LINK_H
#define VERSUS_GAME_LAN_SLAN_SERVER_LINK_H

#include "../../build.h"
#include "../../ipdrv/ipdrv_classes.h"

// SLANServerLink: 0x368 bytes. Its destructor destroys three strings; what they hold is not
// recovered.
class ASLANServerLink : public AUdpLink {
public:
    virtual ~ASLANServerLink();

    BYTE    unk_32c[0x10];
    FString unk_33c;
    FString unk_348;
    FString unk_354;
    BYTE    unk_360[0x8];
};

#endif
