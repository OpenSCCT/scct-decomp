// player_controller_views.h -- methods of the player controller that controllers.h does not have yet
#ifndef CAMPAIGN_ACTOR_PLAYER_CONTROLLER_VIEWS_H
#define CAMPAIGN_ACTOR_PLAYER_CONTROLLER_VIEWS_H

#include "../engine/event_names.h"
#include "../object/class.h"
#include "actor_ticks.h"
#include "controllers.h"

class APlayerControllerSlots;
class FD3DRenderInterface;

// VIEW: part of APlayerController, to be joined with controllers.h. The names are invented.
class APlayerControllerView : public APlayerController {
public:
    void DrawFlashBang(INT Option1, FD3DRenderInterface *RI, UBOOL bCalculateOnly);     // 0x1784b0
    void UpdateRumble(FLOAT DeltaTime);                                                 // 0x178c70, slot 179

    APlayerControllerSlots *ControllerSlots() { return (APlayerControllerSlots *)this; }
};

// VIEW: part of the table of APlayerController, with the signatures that the callers prove.
class APlayerControllerSlots : public AActorSlots {
public:
    TEN_SLOTS(VirtualSlotA)                             // 77 to 86
    TEN_SLOTS(VirtualSlotB)                             // 87 to 96
    TEN_SLOTS(VirtualSlotC)                             // 97 to 106
    TEN_SLOTS(VirtualSlotD)                             // 107 to 116
    TEN_SLOTS(VirtualSlotE)                             // 117 to 126
    TEN_SLOTS(VirtualSlotF)                             // 127 to 136
    TEN_SLOTS(VirtualSlotG)                             // 137 to 146
    TEN_SLOTS(VirtualSlotH)                             // 147 to 156
    TEN_SLOTS(VirtualSlotI)                             // 157 to 166
    TEN_SLOTS(VirtualSlotJ)                             // 167 to 176
    virtual void VirtualSlot177();
    virtual bool CanRumble();                           // 178, the name is invented
    virtual void UpdateRumble(FLOAT DeltaTime);         // 179, the name is invented
};

// Engine.ERumble: 0x48 bytes, what the two motors of the controller do
class UERumble : public UObject {
public:
    FLOAT heavyRumble;  // 0x28
    FLOAT heavyDuration;  // 0x2c
    FLOAT heavyBuildup;  // 0x30
    FLOAT lightRumble;  // 0x34
    FLOAT lightDuration;  // 0x38
    FLOAT lightBuildup;  // 0x3c
    DWORD lightNeedsStartup : 1;  // 0x40
    DWORD heavyNeedsStartup : 1;
    DWORD LightSet : 1;
    DWORD heavySet : 1;
    APlayerController *ownerCtrl;  // 0x44

    void eventUpdate(FLOAT DeltaTime, FLOAT &Heavy, FLOAT &Light);                      // 0x178720
};

#endif // CAMPAIGN_ACTOR_PLAYER_CONTROLLER_VIEWS_H
