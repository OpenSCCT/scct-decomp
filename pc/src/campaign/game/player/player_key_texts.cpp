// player_key_texts.cpp -- AEPlayerController: the name of the key that a command is bound to, in the player's language

#include "../../core/fstring_inline.h"
#include "../../engine/event_names.h"
#include "../../engine/viewport.h"
#include "../../input/input.h"
#include "../../input/interactions.h"
#include "../../object/checked_cast.h"
#include "echelon_player_controller.h"

// VIEW: part of UInteraction, to be joined with interactions.h
class UKeyTextInteraction : public UInteraction {
public:
    FString eventConvertKeyToLocalization(BYTE Key, const FString &KeyName);        // 0x2cf1b0
};

// VIEW: part of AEPlayerController, to be joined with echelon_player_controller.h
class AKeyTextPlayer : public AEPlayerController {
public:
    FString GetKeyText(const TCHAR *Command);                                       // 0x2cf7c0, name invented
};

// UInteraction::eventConvertKeyToLocalization (0x2cf1b0) -- asks the script for the name of a key in the player's
// language. The name is that of the event.
FString UKeyTextInteraction::eventConvertKeyToLocalization(BYTE Key, const FString &KeyName)
{
    struct {
        BYTE Key;
        FString KeyName;
        FString ReturnValue;
    } Parms;
    Parms.Key = Key;
    Parms.KeyName = KeyName;
    ProcessEvent(FindFunctionChecked(ENGINE_ConvertKeyToLocalization), &Parms);
    return Parms.ReturnValue;
}

// AKeyTextPlayer::GetKeyText (0x2cf7c0) -- the name of the key that a command is bound to, or an empty text when the
// player has no keyboard. The name is invented.
FString AKeyTextPlayer::GetKeyText(const TCHAR *Command)
{
    UViewport *Viewport = Cast<UViewport>(Player);
    if (Viewport && Viewport->Input) {
        BYTE Key = Viewport->Input->FindBinding(Command, 0);
        return ((UKeyTextInteraction *)Player->Console)
            ->eventConvertKeyToLocalization(Key, Viewport->Input->GetKeyName(Key));
    }
    return FString();
}
