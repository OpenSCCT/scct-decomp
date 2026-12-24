// rumble_pad.cpp -- the pad's vibration natives of SPlayerController
#include "splayer_geometry.h"
#include "../../engine/interactions.h"
#include "../../magma/interface/interface_interaction.h"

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

inline UBOOL UObject::IsA(UClass *SomeBase) const
{
    for (UClass *TempClass = Class; TempClass; TempClass = (UClass *)TempClass->SuperField) {
        if (TempClass == SomeBase) {
            return 1;
        }
    }
    return 0;
}

// UMagmaInteraction::IsInMenus
inline BYTE UMagmaInteraction::IsInMenus() const { return bInMenus; }

// SBase.SPlayerController.RumblePadStart
void ASPlayerController::execRumblePadStart(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(LowFrequency);
    P_GET_INT(HighFrequency);
    P_GET_FLOAT(Duration);
    P_FINISH;
    if (Player && Player->IsA(UViewport::StaticClass()) && !static_cast<UMagmaInteraction *>(GMagmaInteraction)->IsInMenus()) {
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
