#ifndef VERSUS_MERC_HUD_H
#define VERSUS_MERC_HUD_H

#include "versus_spy_hud.h"

class MercHud : public MgmPlayerHud {
public:
    DWORD HudState;
    BYTE ShutdownActive;
    INT ShutdownStart;
    INT ShutdownEnd;
    BYTE PerturbationActive;

    virtual void InitResources();
    virtual void MercHudSlot32();
    virtual bool UpdateShutdown();
    virtual bool UpdatePerturbation();
};

#endif
