// versus_splayercontroller_rumble_pad.cpp -- the pad's vibration natives of SPlayerController
#include "versus_splayer_geometry.h"

// What reads the pad and the mouse. Method names invented.
class UPlayer : public UObject {
public:
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void StartRumble(INT Pad, INT LowFrequency, INT HighFrequency, FLOAT Duration);
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void EnableRumble(UBOOL bEnable);
};

class UViewport : public UPlayer {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

// The controller of the menus, as far as this native reads it.
class UInteraction : public UObject {
public:
    BYTE     unk_28[0x34 - 0x28];
    BITFIELD unk_34_0 : 1;
    BITFIELD unk_34_1 : 1;
    BITFIELD bMenuOpen : 1;     // name invented

    bool IsMenuOpen() const { return bMenuOpen; }
};
extern UInteraction *GGUIController;

inline UBOOL UObject::IsA(UClass *SomeBase) const
{
    for (UClass *TempClass = Class; TempClass; TempClass = (UClass *)TempClass->SuperField) {
        if (TempClass == SomeBase) {
            return 1;
        }
    }
    return 0;
}

// SBase.SPlayerController.RumblePadStart
void ASPlayerController::execRumblePadStart(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(LowFrequency);
    P_GET_INT(HighFrequency);
    P_GET_FLOAT(Duration);
    P_FINISH;
    if (Player && Player->IsA(UViewport::StaticClass()) && !GGUIController->IsMenuOpen()) {
        Player->StartRumble(-1, LowFrequency, HighFrequency, Duration);
    }
}

// SBase.SPlayerController.RumbleEnable
void ASPlayerController::execRumbleEnable(FFrame &Stack, RESULT_DECL)
{
    P_GET_UBOOL(bEnable);
    P_FINISH;
    if (Player && Player->IsA(UViewport::StaticClass())) {
        Player->EnableRumble(bEnable);
    }
}
