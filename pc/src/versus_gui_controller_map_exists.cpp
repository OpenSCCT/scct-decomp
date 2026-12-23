// versus_gui_controller_map_exists.cpp -- UGUIController::execIsMapExists
#include "versus_build.h"
#include "unreal_containers.h"
#include "versus_unreal_object.h"
#include "versus_unreal_script.h"
#include "versus_unreal_interaction.h"

extern "C" __declspec(dllimport) int __cdecl _wcsicmp(const TCHAR *String1, const TCHAR *String2);

// The object that holds the list of map names, at offset 0x28.
struct UnkType_E31B0 {
    BYTE            unk_0[0x28];
    TArray<FString> unk_28;
};

// FAKEMATCH: stands for the member function at RVA 0xe31b0 that fills the list; the link-time
// code generation gave it a stack `this`.
void __stdcall UnkType_E31B0_Fill(UnkType_E31B0 *This);

// The object whose pointer is stored at RVA 0x9923c4; only the member at 0x184 is used here.
struct UnkType_9923C4 {
    BYTE           unk_0[0x184];
    UnkType_E31B0 *unk_184;
};

extern UnkType_9923C4 *unk_9923c4;

// Engine.BaseGUIController: 0xc50 bytes
class UBaseGUIController : public UInteraction {
public:
    BYTE unk_34[0xc50 - 0x34];
};

// GUI.GUIController. Only the native defined here is declared; the members are declared in
// versus_gui_controller_types.h.
class UGUIController : public UBaseGUIController {
public:
    void execIsMapExists(FFrame &Stack, void *const Result);
};

// UGUIController::execIsMapExists
// Returns whether the list of map names holds the given name, ignoring case.
void UGUIController::execIsMapExists(FFrame &Stack, void *const Result)
{
    FString        MapName;
    UnkType_E31B0 *List;
    INT            i;
    INT            Count;

    Stack.Step(Stack.Object, &MapName);
    Stack.Code++;
    List = unk_9923c4->unk_184;
    if (List->unk_28.ArrayNum == 0) {
        UnkType_E31B0_Fill(List);
    }
    for (i = 0; i < List->unk_28.ArrayNum; i++) {
        if (_wcsicmp(*((FString *)List->unk_28.Data)[i], *MapName) == 0) {
            break;
        }
    }
    Count = List->unk_28.ArrayNum;
    *(UBOOL *)Result = i != Count;
}
