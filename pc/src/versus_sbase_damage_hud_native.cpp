// versus_sbase_damage_hud_native.cpp -- the script shows a player how he is hurt
#define VERSUS_VECTOR_IS_ZERO_CALLED   // retail calls the copy out of line
#include "versus_splayer_moves.h"

// FAKEMATCH: the original is ASPlayerController itself. versus_sbase_damage_hud.h declares the
// method, 0x1b0990, and its native in this class.
class ASPlayerControllerDamageHud : public ASPlayerController {
public:
    void ClientDamageHudEffect(INT DamageType);
    DECLARE_NATIVE(execClientDamageHudEffect)
};

// SBase.SPlayerController.ClientDamageHudEffect
void ASPlayerControllerDamageHud::execClientDamageHudEffect(FFrame &Stack, RESULT_DECL)
{
    P_GET_BYTE(DamageType);
    P_FINISH;
    ClientDamageHudEffect(DamageType);
}

// Scaffolding for the link, not part of the unit.
typedef void (ASPlayerControllerDamageHud::*PlayerNative)(FFrame &Stack, RESULT_DECL);
void EscapeNative(PlayerNative);
void Driver_DamageHudNative()
{
    EscapeNative(&ASPlayerControllerDamageHud::execClientDamageHudEffect);
}
