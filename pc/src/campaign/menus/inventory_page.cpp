// inventory_page.cpp -- what a page does on which the player chooses an item while the key is held
//
// The names are invented, except those of the widgets and pages, which the program looks up by their text.

#include "inventory_page.h"
#include "key_event.h"
#include "widget_access.h"
#include "../core/app_text.h"
#include "../core/fstring_inline.h"
#include "../engine/input_key.h"
#include "../game/mission/inventory.h"
#include "../game/objects/main_gun.h"
#include "../game/objects/weapon_attachment.h"
#include "../game/pawn/echelon_pawn.h"
#include "../game/player/echelon_player_controller.h"
#include "../magma/page_stack.h"

// CInventoryPage::Close
bool CInventoryPage::Close()
{
    Package = 0;
    Page = 0;
    SelectedItem = 0;
    bVisible = false;
    return true;
}

// CInventoryPage::IsShown
bool CInventoryPage::IsShown()
{
    return Manager->IsTopPage(Page);
}

// CInventoryPage::HasController
bool CInventoryPage::HasController()
{
    return Manager->GetController() ? true : false;
}

// CInventoryPage::Open
bool CInventoryPage::Open(magma::Package *InPackage)
{
    Package = InPackage;
    if (!InPackage)
        return false;
    bVisible = false;
    ShareIcon = InPackage->FindMaterial("QI_share_icon");
    return true;
}

// CInventoryPage::UseSelection: takes the selected item, or the one before when the key was only touched
bool CInventoryPage::UseSelection()
{
    AEPlayerController *Controller = (AEPlayerController *)Manager->GetController();
    if (!Controller)
        return false;
    AEPawn *Pawn = Controller->EPawn;
    UEInventory *Inventory = Pawn ? Pawn->FullInventory : 0;
    if (!Inventory)
        return false;
    if (SelectedItem) {
        if (ActiveSeconds <= 0.15f) {
            if (Controller->ActiveGun != Controller->MainGun || !Controller->eventSwitchAttachment()) {
                Inventory->SetPreviousItem();
                return true;
            }
        } else {
            Inventory->SetSelectedItem(SelectedItem);
        }
    }
    return true;
}

// CInventoryPage::OnPageActivated
bool CInventoryPage::OnPageActivated(magma::Page *InPage)
{
    if (InPage->id == Page->GetId()) {
        ActiveSeconds = 0;
        Manager->SetCursorPosition(CursorPosition);
        return true;
    }
    return false;
}

// CInventoryPage::OnPageDeactivated
bool CInventoryPage::OnPageDeactivated(magma::Page *InPage)
{
    if (InPage->id == Page->GetId()) {
        ActiveSeconds = 0;
        CursorPosition = magma::Point(Manager->GetPageStack()->mousePosition);
        if (Page->visible)
            Page->PopCursor();
        return true;
    }
    return false;
}

// CInventoryPage::OnPageTick: shows the page once the key was held long enough
bool CInventoryPage::OnPageTick(magma::Page *InPage, FLOAT Seconds)
{
    if (InPage->id == Page->GetId()) {
        ActiveSeconds += Seconds;
        if (ActiveSeconds >= 0.15f && Page && !Page->visible) {
            Page->SetVisible(true, false);
            Manager->AddCursor(Page);
            bVisible = true;
            if (!bSoundPlayed) {
                bSoundPlayed = true;
                PlaySound(Manager->Interaction->m_sndPlayOpenQInventory);
            }
        }
        return true;
    }
    return false;
}

// CInventoryPage::CInventoryPage
CInventoryPage::CInventoryPage(CMenuManager *InManager)
    : Manager(InManager), Package(0), Page(0), ShareIcon(0), SelectedItem(0), bVisible(false), bSoundPlayed(false),
      ActiveSeconds(0)
{
}

// CInventoryPage::OnKeyUp
bool CInventoryPage::OnKeyUp(magma::Widget &Widget, const magma::KeyEvent &Event)
{
    bool bHandled = false;
    if (static_cast<const FBoundKeyEvent &>(Event).IsCommand(L"QuickInventory")) {
        UseSelection();
        Show(false);
        bHandled = true;
    }
    Manager->bKeyHandled = bHandled;
    return bHandled;
}

// CInventoryPage::OnKeyDown
bool CInventoryPage::OnKeyDown(magma::Widget &Widget, const magma::KeyEvent &Event)
{
    const FBoundKeyEvent &Key = static_cast<const FBoundKeyEvent &>(Event);
    bool bHandled = false;
    if (Key.IsCommand(L"QuickInventory")) {
        Show(false);
        bHandled = true;
    } else if (Key.IsCommand(L"StrafeLeft") || Key.IsCommand(L"AnalogLeft") || Key.key == IK_Left) {
        bHandled = Move(MOVE_LEFT);
    } else if (Key.IsCommand(L"StrafeRight") || Key.IsCommand(L"AnalogRight") || Key.key == IK_Right) {
        bHandled = Move(MOVE_RIGHT);
    } else if (Key.IsCommand(L"MoveForward") || Key.IsCommand(L"AnalogUp") || Key.key == IK_Up) {
        bHandled = Move(MOVE_UP);
    } else if (Key.IsCommand(L"MoveBackward") || Key.IsCommand(L"AnalogDown") || Key.key == IK_Down) {
        bHandled = Move(MOVE_DOWN);
    }
    Manager->bKeyHandled = bHandled;
    return bHandled;
}

// CInventoryPage::FindIcon
magma::Material *CInventoryPage::FindIcon(AEInventoryItem *Item)
{
    if (!Item)
        return 0;
    FString Name(L"");
    FString AttachName(L"");
    Name = Item->ItemName;
    AEMainGun *Gun = Cast<AEMainGun>(Item);
    if (Gun && Gun->ActiveAttach)
        AttachName = Gun->ActiveAttach->AttachName;
    FString IconName(L"");
    if (AttachName == L"")
        IconName = FString::Printf(L"icon_%s", *Name);
    else
        IconName = FString::Printf(L"icon_%s_%s", *Name, *AttachName);
    return Package->FindMaterial(appToAnsi(*IconName.Locs()));
}

// CInventoryPage::GetItemName
FString CInventoryPage::GetItemName(AEInventoryItem *Item)
{
    FString Name(L"");
    if (Item) {
        FString Key(*Item->ItemName);
        Name = Localize(*Key.Caps(), L"Name", L"Localization\\Equipments", 0, 0, 1);
    }
    return Name;
}
