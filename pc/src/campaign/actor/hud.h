// hud.h -- AHUD
#ifndef CAMPAIGN_ACTOR_HUD_H
#define CAMPAIGN_ACTOR_HUD_H

#include "actor.h"

class APlayerController;
class UFont;

// Engine.HUD: 0x2dc bytes
class AHUD : public AActor {
public:
    UFont *SmallFont;  // 0x2b4
    UFont *MedFont;  // 0x2b8
    UFont *BigFont;  // 0x2bc
    UFont *LargeFont;  // 0x2c0
    FStringNoInit HUDConfigWindowType;  // 0x2c4
    AHUD *nextHUD;  // 0x2d0
    APlayerController *PlayerOwner;  // 0x2d4
    DWORD bShowDebugInfo : 1;  // 0x2d8
    DWORD bHideHUD : 1;

    void execDraw3DLine(FFrame &Stack, void *const Result);
};

#endif // CAMPAIGN_ACTOR_HUD_H
