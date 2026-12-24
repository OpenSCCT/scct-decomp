// retinal_scanner.h -- AERetinalScanner
#ifndef CAMPAIGN_GAME_OBJECTS_RETINAL_SCANNER_H
#define CAMPAIGN_GAME_OBJECTS_RETINAL_SCANNER_H

#include "door_opener.h"
#include "../ingredient_event_names.h"

class UClass;
class APawn;
class AEPawn;
class AEPlayerController;
class AEchelonGameInfo;
class AEchelonLevelInfo;

enum ECHELON_RETINAL_SCAN_STATUS {
    ERSS_WAITING,
    ERSS_SCANNING,
    ERSS_PROCESSING,
    ERSS_GRANTING,
    ERSS_DENYING,
};

// EchelonIngredient.ERetinalScanner: 0x440 bytes, 182 virtual functions
class AERetinalScanner : public AEDoorOpener {
public:
    BYTE eRetinalScanStatus;  // ECHELON_RETINAL_SCAN_STATUS
    UClass *RequiredClass;  // class<Echelon.EPawn>
    UClass *GrantedClass;  // class<Echelon.EPawn>
    TArrayNoInit<AEPawn *> GrantedPawns;
    AEPawn *User;
    AEPlayerController *oPC;
    AEchelonLevelInfo *ELevel;
    AEchelonGameInfo *eGame;
    DWORD bWasAGrabbedScan : 1;
    DWORD GrantedByRequiredPawn : 1;

    virtual ~AERetinalScanner() { ConditionalDestroy(); }

    // Replaced functions of the base classes.
    virtual void Hacked(const eGOMsgEvent &event, AEPlayerController *hacker);
    virtual void DoorClosed();

    // Events that the scripts define.
    UBOOL eventIsGranted(AEPawn *Pawn, UBOOL skipObjectState)
    {
        struct {
            AEPawn *Pawn;
            UBOOL skipObjectState;
            UBOOL ReturnValue;
        } Parms;
        Parms.ReturnValue = 0;
        Parms.Pawn = Pawn;
        Parms.skipObjectState = skipObjectState;
        ProcessEvent(FindFunctionChecked(INGREDIENT_IsGranted), &Parms);
        return Parms.ReturnValue;
    }
    void eventValidateCoopUser(APawn *Scanned, UBOOL primary)
    {
        struct {
            APawn *Scanned;
            UBOOL primary;
        } Parms;
        Parms.Scanned = Scanned;
        Parms.primary = primary;
        ProcessEvent(FindFunctionChecked(INGREDIENT_ValidateCoopUser), &Parms);
    }
    void eventValidateUser(APawn *Scanned)
    {
        struct {
            APawn *Scanned;
        } Parms;
        Parms.Scanned = Scanned;
        ProcessEvent(FindFunctionChecked(INGREDIENT_ValidateUser), &Parms);
    }

    DECLARE_LAZY_CLASS_IN(AERetinalScanner, L"EchelonIngredient")
};

#endif // CAMPAIGN_GAME_OBJECTS_RETINAL_SCANNER_H
