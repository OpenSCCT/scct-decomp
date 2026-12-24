// player_input.h -- UPlayerInput, the settings of the mouse of a player
#ifndef CAMPAIGN_ACTOR_PLAYER_INPUT_H
#define CAMPAIGN_ACTOR_PLAYER_INPUT_H

#include "../object/object.h"

// Engine.PlayerInput: 0x30 bytes
class UPlayerInput : public UObject {
public:
    DWORD bInvertMouseUp : 1;
    DWORD bInvertMouseSide : 1;
    FLOAT MouseSensitivity;

    DECLARE_LAZY_CLASS_IN(UPlayerInput, L"Engine")
};

#endif // CAMPAIGN_ACTOR_PLAYER_INPUT_H
