// interaction_hud.cpp -- the list of objects the player can use from where he stands
#include "hud_page_actors.h"
#include "mgm_hud_pages.h"
#include "../magma/files.h"
#include "../magma/children.h"
#include "../magma/inline_lookups.h"
#include "../magma/contents.h"

// GetArea
__forceinline MgmArea *GetArea(MgmPackage *Package, MgmId Id)
{
    return Package->FindArea(Id);
}

// FindMgmArea
__forceinline MgmArea *FindMgmArea(MgmPackage *Package, const ANSICHAR *Name)
{
    return GetArea(Package, MgmNameId(Name));
}

// FindMgmChild
__forceinline MgmChild *FindMgmChild(MgmArea *Area, const ANSICHAR *Name)
{
    return Area->GetChild(Name);
}

// GetListContent
static inline MgmList *GetListContent(const MgmChild *Child)
{
    return static_cast<MgmList *>(Child->Content);
}

// MgmInteractionPage::RefreshList
void MgmInteractionPage::RefreshList()
{
    List->Clear();
    INT Selected = -1;
    INT Line = 0;
    for (INT i = 0; i < Controller->IManager->NbObjects; i++) {
        if (Controller->IManager->Interactions[i] &&
            Controller->IManager->Interactions[i]->IsUsableBy(Controller)) {
            List->AddLine(*Controller->IManager->Interactions[i]->Description, 0);
            if (i == Controller->IManager->SelectedInteractions)
                Selected = Line;
            Line++;
        }
    }
    if (Controller->bUsing) {
        List->SetSelectionFlags(1, 0);
        if (Selected >= 0 && Selected < List->GetLineCount())
            List->Select(Selected, 0);
    } else {
        List->SetSelectionFlags(0, 0);
    }
    List->bEnabled = 0;
}

// MgmInteractionPage::InitResources
void MgmInteractionPage::InitResources()
{
    Controller = static_cast<ASPlayerController *>(GetMgmPlayerController());
    PlaySound(Controller->Snd_OpenInteraction);
    List = GetListContent(FindChild("ListChoix"));
    FindMgmChild(FindMgmArea(Package, "B_InterChoice"), "IconStickyCamA")->Visible = 0;
    MgmHudPage::InitResources();
}

// MgmInteractionPage::OnTick
bool MgmInteractionPage::OnTick(MgmPage *Shown, FLOAT DeltaSeconds)
{
    if (!Controller->IManager->HasUsableInteractions())
        return true;
    RefreshList();
    return false;
}
