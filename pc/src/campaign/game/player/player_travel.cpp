// player_travel.cpp -- AEPlayerController: what a player takes along into the next map
// The names of the two methods are not known. They are named after their place in the table of virtual functions.

#include "../../core/app_text.h"
#include "../../core/compiled_out_check.h"
#include "../../core/output_device.h"
#include "../../engine/engine.h"
#include "../../level/level.h"
#include "../mission/inventory.h"
#include "../objects/player_info.h"
#include "../pawn/echelon_pawn.h"
#include "echelon_player_controller.h"

// The text that WriteProfile wrote, kept from one map to the next. The name is invented.
extern TArray<BYTE> GTravelProfile;             // 0x1122ed0c

// VIEW: part of AEPlayerController, to be joined with echelon_player_controller.h: the types of the arguments
class ATravellingPlayer : public AEPlayerController {
public:
    virtual void VirtualSlot176(FOutputDevice &Ar, UBOOL bTravel);      // 176: 0x2cecb0
    virtual void VirtualSlot177(const FString &Options);                // 177: 0x2cee00
};

// AEPlayerController::VirtualSlot176 (0x2cecb0) -- adds the player's options to an address, and puts the profile aside
// when the player travels.
void ATravellingPlayer::VirtualSlot176(FOutputDevice &Ar, UBOOL bTravel)
{
    Ar.Logf(L"PLAYERNAME=%s ", *playerInfo->PlayerName);
    if (bTravel) {
        Ar.Logf(L"TRAVELDATA=TRUE ");
        FStringOutputDevice Text;
        WriteProfile(Text);
        TArray<BYTE> Data;
        INT Size = (Text.Len() + 1) * sizeof(TCHAR);
        Data.Add(Size);
        appMemcpy(&Data(0), *Text, Size);
        GTravelProfile = Data;
    } else {
        Ar.Logf(L"TRAVELDATA=FALSE ");
    }
}
