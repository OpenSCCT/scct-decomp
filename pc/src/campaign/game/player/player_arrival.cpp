// player_arrival.cpp -- AEPlayerController: what a player gets back in the next map
// The name of the method is not known. It is named after its place in the table of virtual functions.

#include "../../core/app_text.h"
#include "../../core/compiled_out_check.h"
#include "../../core/output_device.h"
#include "../../engine/engine.h"
#include "../../level/level.h"
#include "../mission/inventory.h"
#include "../objects/inventory_item.h"
#include "../pawn/echelon_pawn.h"
#include "echelon_player_controller.h"

// The text that WriteProfile wrote, kept from one map to the next. The name is invented.
extern TArray<BYTE> GTravelProfile;             // 0x1122ed0c

// VIEW: part of AEPlayerController, to be joined with echelon_player_controller.h: the type of the argument
class AArrivingPlayer : public AEPlayerController {
public:
    virtual void VirtualSlot177(const FString &Options);                // 177: 0x2cee00
};

// VIEW: part of ULevel, to be joined with level.h
class UEngineLevel : public ULevel {
public:
    UEngine *GetEngine() const { return Engine; }       // name invented
};

// AEPlayerController::VirtualSlot177 (0x2cee00) -- reads the options of the address: loads the saved game they name, or
// takes over the profile of the last map.
void AArrivingPlayer::VirtualSlot177(const FString &Options)
{
    TCHAR SaveName[1024];
    const TCHAR *Text = *Options;
    if (Parse(Text, L"SAVEGAME=", SaveName, 1024)) {
        FString Command(L"LOADGAME FILENAME=\"");
        Command += SaveName;
        Command += L"\"";
        ((UEngineLevel *)XLevel)->GetEngine()->Exec(*Command, *GError);

        return;
    }

    UBOOL bTravelData = 0;
    if (ParseUBOOL(Text, L"TRAVELDATA=", bTravelData) && bTravelData) {
        check(Text);
        TArray<BYTE> Data;
        Data = GTravelProfile;
        const TCHAR *Profile = (const TCHAR *)&Data(0);
        if (Profile) {
            EPawn->DynInitialInventory.Empty();
            EPawn->FullInventory->RemoveAllItems();
            ReadProfile(Profile);
        }
        return;
    }
    eventAddMultiMapInformation();
}
