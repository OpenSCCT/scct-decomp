// controller_map_list.cpp -- the map list native of GUI.GUIController
#include "gui_controller_layout.h"
#include "../core/global_context.h"
#include "list_elem_destroy.h"

// Every map name the game found on disk. The names are invented.
struct FMapListManager {
    BYTE            unk_0[0x28];
    TArray<FString> Maps;

    void LoadMaps();
};

// TArray<FGUIListElem>::Empty: kept out of line
template<> __declspec(noinline) void TArray<FGUIListElem>::Empty(INT Slack)
{
    for (INT i = 0; i < ArrayNum; i++)
        (&(*this)(i))->~FGUIListElem();
    FArray::Empty(sizeof(FGUIListElem), Slack);
}

// UGUIController::execGetMapList
// Fills a list control with the names of every map the game found.
void UGUIController::execGetMapList(FFrame &Stack, RESULT_DECL)
{
    P_GET_STR(Prefix);
    P_GET_OBJECT(UGUIList, List);
    P_FINISH;

    FMapListManager *Manager = (FMapListManager *)GGlobalContext->unk_184;
    if (!Manager->Maps.Num())
        Manager->LoadMaps();
    List->Elements.Empty(0);
    INT First = List->Elements.AddZeroed(Manager->Maps.Num());
    for (INT i = 0; i < Manager->Maps.Num(); i++)
        List->Elements(First++).Item = Manager->Maps(i);
    List->ItemCount = List->Elements.Num();
}
