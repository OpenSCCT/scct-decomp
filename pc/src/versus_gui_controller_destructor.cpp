// versus_gui_controller_destructor.cpp -- UGUIController::~UGUIController
//
// The destructor runs UObject::ConditionalDestroy before the members and the parent class
// are destroyed.
#include "versus_build.h"
#include "unreal_containers.h"
#include "versus_unreal_object.h"
#include "versus_unreal_interaction.h"
#include "versus_ltcg.h"
#include "versus_memory_operators.h"

class UGUIPage;

// Engine.BaseGUIController: 0xc50 bytes. Its destructor is at RVA 0xab4c0.
class UBaseGUIController : public UInteraction {
public:
    virtual ~UBaseGUIController();

    BYTE unk_34[0xc50 - 0x34];
};

// GUI.GUIController: 0xe9c bytes
class UGUIController : public UBaseGUIController {
public:
    virtual ~UGUIController();

    FString               serverSaidInvalidCdKey;
    FString               portAlreadyUsed1;
    FString               portAlreadyUsed2;
    TArrayLtcg<UnkType_4> unk_c74;
    UGUIPage             *ActivePage;
    TArrayLtcg<UnkType_4> unk_c84;
    TArrayLtcg<UnkType_4> unk_c90;
    TArray<UnkType_4>     StyleNames;
    TArrayLtcg<UnkType_4> unk_ca8;
    TArray<UnkType_C>     MouseCursorOffset;
    TArrayLtcg<UnkType_4> unk_cc0;
    INT                   MouseX;
    INT                   MouseY;
    INT                   LastMouseX;
    INT                   LastMouseY;
    BYTE                  unk_cdc[0x14];
    FLOAT                 ButtonRepeatDelay;
    BYTE                  RepeatKey;
    FLOAT                 RepeatDelta;
    FLOAT                 RepeatTime;
    FLOAT                 CursorFade;
    INT                   CursorStep;
    FLOAT                 FastCursorFade;
    INT                   FastCursorStep;
    BYTE                  unk_d10[0x14];
    FString               GameResolution;
    BYTE                  unk_d30[0x24];
    TArray<FString>       StateGame;
    BYTE                  iLastLobby[0x4];
    FString               CorruptedMap;
    FString               CorruptedLegend;
    FString               MissingMap;
    FString               ServerFull;
    FString               Kicked;
    FString               Banned;
    FString               NeedPassword;
    FString               WrongPassword;
    TArray<FString>       NameMode;
    TArray<FString>       TextSpy;
    TArray<FString>       TextSentry;
    TArrayLtcg<UnkType_4> unk_de8;
    FString               ErrVersionMisMatch;
    FString               ErrPunkMisMatch;
    BYTE                  unk_e0c[0x68];
    FString               CreateMatchWantedPassWord;
    FString               CreateMatchWantedName;
    BYTE                  unk_e8c[0x10];
};

// UGUIController::~UGUIController
UGUIController::~UGUIController()
{
    ConditionalDestroy();
}
