// versus_string_parameter_natives.cpp -- script natives that read their string parameters and
// do nothing else
#include "versus_build.h"
#include "unreal_containers.h"
#include "versus_unreal_object.h"
#include "versus_unreal_script.h"
#include "versus_unreal_interaction.h"

// Engine.BaseGUIController: 0xc50 bytes
class UBaseGUIController : public UInteraction {
public:
    BYTE unk_34[0xc50 - 0x34];
};

// GUI.GUIController. Only the natives defined here are declared; the members are declared
// in versus_gui_controller_types.h. The linker folded identical natives of other classes
// into these two addresses.
class UGUIController : public UBaseGUIController {
public:
    void execUpdateDedicatedServerTitle(FFrame &Stack, void *const Result);
    void execLaunchNewImage(FFrame &Stack, void *const Result);
};

// UGUIController::execUpdateDedicatedServerTitle
// Reads one string parameter and ignores it.
void UGUIController::execUpdateDedicatedServerTitle(FFrame &Stack, void *const Result)
{
    FString Title;
    Stack.Step(Stack.Object, &Title);
    Stack.Code++;
}

// UGUIController::execLaunchNewImage
// Reads two string parameters and ignores them.
void UGUIController::execLaunchNewImage(FFrame &Stack, void *const Result)
{
    FString First;
    Stack.Step(Stack.Object, &First);
    FString Second;
    Stack.Step(Stack.Object, &Second);
    Stack.Code++;
}
