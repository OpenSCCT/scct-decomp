// key_button.h -- AEKeyButton
#ifndef CAMPAIGN_GAME_OBJECTS_KEY_BUTTON_H
#define CAMPAIGN_GAME_OBJECTS_KEY_BUTTON_H

#include "gameplay_object.h"
#include "../ingredient_event_names.h"

class UStaticMesh;

// EchelonIngredient.EKeyButton: 0x420 bytes, 180 virtual functions
class AEKeyButton : public AEGameplayObject {
public:
    FVector RelativeOffset;
    FStringNoInit value;
    BYTE ByteValue;
    UStaticMesh *TextMesh;
    DWORD bFading : 1;

    virtual ~AEKeyButton() { ConditionalDestroy(); }

    // Events that the scripts define.
    void eventSetRelativeOffset(FVector offset)
    {
        struct {
            FVector offset;
        } Parms;
        Parms.offset = offset;
        ProcessEvent(FindFunctionChecked(INGREDIENT_SetRelativeOffset), &Parms);
    }
    void eventPush(UBOOL bShouldFade)
    {
        struct {
            UBOOL bShouldFade;
        } Parms;
        Parms.bShouldFade = bShouldFade;
        ProcessEvent(FindFunctionChecked(INGREDIENT_Push), &Parms);
    }

    DECLARE_LAZY_CLASS_IN(AEKeyButton, L"EchelonIngredient")
};

#endif // CAMPAIGN_GAME_OBJECTS_KEY_BUTTON_H
