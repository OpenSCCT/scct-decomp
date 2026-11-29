// versus_gui_controller_destructor.cpp -- UGUIController::~UGUIController
//
// The destructor runs UObject::ConditionalDestroy before the members and the parent class
// are destroyed.
#include "versus_build.h"
#include "unreal_containers.h"
#include "unreal_object.h"
#include "unreal_interaction.h"
#include "versus_ltcg.h"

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

    FString               unk_c50;
    FString               unk_c5c;
    FString               unk_c68;
    TArrayLtcg<UnkType_4> unk_c74;
    UGUIPage             *ActivePage;
    TArrayLtcg<UnkType_4> unk_c84;
    TArrayLtcg<UnkType_4> unk_c90;
    TArray<UnkType_4>     unk_c9c;
    TArrayLtcg<UnkType_4> unk_ca8;
    TArray<UnkType_C>     unk_cb4;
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
    FString               unk_d24;
    BYTE                  unk_d30[0x24];
    TArray<FString>       unk_d54;
    BYTE                  unk_d60[0x4];
    FString               unk_d64;
    FString               unk_d70;
    FString               unk_d7c;
    FString               unk_d88;
    FString               unk_d94;
    FString               unk_da0;
    FString               unk_dac;
    FString               unk_db8;
    TArray<FString>       unk_dc4;
    TArray<FString>       unk_dd0;
    TArray<FString>       unk_ddc;
    TArrayLtcg<UnkType_4> unk_de8;
    FString               unk_df4;
    FString               unk_e00;
    BYTE                  unk_e0c[0x68];
    FString               unk_e74;
    FString               unk_e80;
    BYTE                  unk_e8c[0x10];
};

// UGUIController::~UGUIController
UGUIController::~UGUIController()
{
    ConditionalDestroy();
}
