// game_flow.h -- FGameFlow, the program's way through its menus, loading screens and maps
//
// The class is named by the tag under which it is allocated ("FGameFlow", 0x108 bytes). All other names are invented.
#ifndef CAMPAIGN_ENGINE_GAME_FLOW_H
#define CAMPAIGN_ENGINE_GAME_FLOW_H

#include "../core/containers.h"

class FGameFlow {
public:
    virtual ~FGameFlow();

    BYTE unk_4[0x94];
    INT State;                      // 0x98, 1 while a map is played; a guess
};

extern FGameFlow *GGameFlow;        // 0x111fa2c8

#endif // CAMPAIGN_ENGINE_GAME_FLOW_H
