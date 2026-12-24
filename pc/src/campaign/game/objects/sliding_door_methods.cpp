// sliding_door_methods.cpp -- AESlidingDoor: doors that slide
#include "../../script/script_frame.h"
#include "../../actor/pawns.h"
#include "../../actor/level_infos.h"
#include "../../engine/game_info_class.h"
#include "../../core/app_text.h"
#include "../player/echelon_player_controller.h"
#include "../interactions/door_interaction.h"
#include "door_opener.h"
#include "../hud/eev.h"
#include "laser_mic_volume.h"
#include "sliding_door.h"

// Unk_10a575b0: whether two numbers differ by less than a tolerance, as 1 or 0. The name is that of
// math/scalar.cpp.
float Unk_10a575b0(float First, float Second, float Tolerance);

// AESlidingDoor::PostBeginPlay: overrides the function of AEBaseDoor.
void AESlidingDoor::PostBeginPlay()
{
    OpenedPosition = SlideOffset;
    AEBaseDoor::PostBeginPlay();
}

// AESlidingDoor::GetInteraction: overrides the virtual function in slot 190.
AEInteractObject *AESlidingDoor::GetInteraction(APawn *pawn)
{
    if (Interaction)
        return Interaction;
    return AEBaseDoor::GetInteraction(pawn);
}

// AESlidingDoor::GetActions: overrides the virtual function in slot 191. Says what a character can
// do with the door: slide it open or shut.
void AESlidingDoor::GetActions(APawn *pawn, stDoorAction &op, stDoorAction &st, stDoorAction &ba,
    stDoorAction &br, stDoorAction &cl, stDoorAction &pi, stDoorAction &opt)
{
    switch (eStatus) {
    case DST_Closed:
    case DST_Closing:
        op.bDoAction = 1;
        op.eAction = DACT_OpenSlide;
        op.sAction = Localize(L"Interaction", L"DoorSlideOpen", L"Localization\\HUD", 0, 0, 1);
        break;
    case DST_Opened:
    case DST_Opening:
        cl.bDoAction = 1;
        cl.eAction = DACT_CloseSlide;
        cl.sAction = Localize(L"Interaction", L"DoorSlideClose", L"Localization\\HUD", 0, 0, 1);
        break;
    }
}

// AESlidingDoor::OpenerTrigger: overrides the virtual function in slot 193. The scripts hear of it
// as well.
void AESlidingDoor::OpenerTrigger(AEDoorOpener *other, APawn *instigator)
{
    AEBaseDoor::OpenerTrigger(other, instigator);
    eventTrigger(other, instigator, NAME_None);
}
