// versus_sbase_string_destructors.cpp -- destructors of the SBase script classes that own many
// strings and arrays
//
// Each destructor runs UObject::ConditionalDestroy before the members and the parent class are
// destroyed. Parent classes list the size the executable gives them, not their members.
#include "versus_member_array_types.h"
#include "versus_memory_operators.h"

// The array and string members of a script class. The class object constructs them, so the C++
// types have no constructor work of their own; the destructor is the parent's.
template<class T> class TArrayNoInit : public TArray<T> {
public:
    TArrayNoInit() {}
};

class FStringNoInit : public FString {
public:
    FStringNoInit() {}
};

class AActor : public UObject {
public:
    virtual ~AActor();
    BYTE unk_28[0x2f8 - 0x28];
};

class APlayerController : public AActor {
public:
    virtual ~APlayerController();
    BYTE unk_2f8[0x7a8 - 0x2f8];
};

class ASGadget : public AActor {
public:
    virtual ~ASGadget();
    BYTE unk_2f8[0x350 - 0x2f8];
};

class UPersistentData : public UObject {
public:
    virtual ~UPersistentData();
    BYTE unk_28[0x7c - 0x28];
};

class ASPlayerController : public APlayerController {
public:
    virtual ~ASPlayerController();

    FStringNoInit TextGadgetRefillDoneOnMate;
    FStringNoInit TextNoSurface;
    FStringNoInit TextTooFar;
    FStringNoInit TextNoModemLeft;
    FStringNoInit TextJammered;
    FStringNoInit TextModemCantSee;
    FStringNoInit TextNeutralizationInProgress;
    FStringNoInit TextAlreadyNeutralized;
    FStringNoInit TextWrongPosition;
    FStringNoInit ERAllObjectives;
    FStringNoInit ER1Objective;
    FStringNoInit ERAlarmsAndObjectives;
    FStringNoInit ERAlarmsOnly;
    FStringNoInit EROff;
    FStringNoInit MineOff;
    FStringNoInit SpyTrapOff;
    FStringNoInit PresDetectOff;
    FStringNoInit MissionFailed;
    FStringNoInit MissionSuccessful;
    FStringNoInit ServerQuit;
    FStringNoInit ClientQuitByServer;
    FStringNoInit TextNoStickyCamAvailable;
    FStringNoInit TextCantSpawnStickyCam;
};

class ASGadMultiMinesLauncher : public ASGadget {
public:
    virtual ~ASGadMultiMinesLauncher();

    BYTE          unk_350[0x37c - 0x350];
    FStringNoInit MineName[5];
    FStringNoInit SpawnText[4];
    INT           CanUse[5];
    FLOAT         fMaxOppositeWallDistance[3];
    INT           iCurrentMineType;
    INT           iNbMineMax;
    FStringNoInit TextTooManyMineInMap;
    FStringNoInit TextCanSpawnMine;
};

class USPersistentData : public UPersistentData {
public:
    virtual ~USPersistentData();

    BYTE                unk_7c[0xc4 - 0x7c];
    TArrayNoInit<INT>   RandomMaps;
    INT                 LastTutoTeam;
    FStringNoInit       TutoMapsA[5];
    FStringNoInit       TutoMapsD[4];
    BYTE                unk_140[0x148 - 0x140];
    FStringNoInit       sStatPlayerName[4];
    BYTE                unk_178[0x1ac - 0x178];
    FStringNoInit       sPlayerNameInMenus;
};

// ASPlayerController::~ASPlayerController
ASPlayerController::~ASPlayerController()
{
    ConditionalDestroy();
}

// ASGadMultiMinesLauncher::~ASGadMultiMinesLauncher
ASGadMultiMinesLauncher::~ASGadMultiMinesLauncher()
{
    ConditionalDestroy();
}

// USPersistentData::~USPersistentData
USPersistentData::~USPersistentData()
{
    ConditionalDestroy();
}
