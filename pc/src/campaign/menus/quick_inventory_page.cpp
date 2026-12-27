// quick_inventory_page.cpp -- the items and the gun of the player around a wheel
//
// The names are invented, except those of the widgets and pages, which the program looks up by their text.

#include "inventory_page.h"
#include "widget_access.h"
#include "../core/app_text.h"
#include "../core/compiled_out_check.h"
#include "../core/fstring_inline.h"
#include "../game/objects/launcher_attach.h"
#include "../game/mission/echelon_game_info.h"
#include "../game/mission/echelon_level_info.h"
#include "../game/mission/inventory.h"
#include "../game/objects/main_gun.h"
#include "../game/objects/secondary_ammo.h"
#include "../game/objects/weapon_attachment.h"
#include "../game/pawn/echelon_pawn.h"
#include "../game/player/echelon_player_controller.h"
#include "../magma/page_stack.h"
#include "quick_inventory_slots.h"

// CQuickInventoryPage::OnMouseUp
bool CQuickInventoryPage::OnMouseUp(magma::Widget &Widget, const magma::MouseEvent &Event)
{
    UseSelection();
    Show(false);
    Manager->bKeyHandled = true;
    return true;
}

// CQuickInventoryPage::HideSlots
void CQuickInventoryPage::HideSlots()
{
    for (INT i = 0; i < ItemSlots.Num(); i++)
        ItemSlots(i)->visible = false;
    for (INT j = 0; j < AmmoSlots.Num(); j++)
        AmmoSlots(j)->visible = false;
    GunArea->visible = false;
}

// CQuickInventoryPage::SetSlot
void CQuickInventoryPage::SetSlot(magma::Widget *Slot, magma::Widget *Previous, magma::Widget *Gun,
                                  AEInventoryItem *Item)
{
    magma::AreaInst *Instance = (magma::AreaInst *)Slot->content;
    Instance->SetDefaultMaterial(0);
    Instance->SetMaterial("I_ItemImage", FindIcon(Item));
    if (Previous)
        Previous->SetNeighbor(magma::DIRECTION_Left, Slot);
    Slot->SetNeighbor(magma::DIRECTION_Right, Previous);
    Slot->SetNeighbor(magma::DIRECTION_Down, Gun);
    Slot->SetNeighbor(magma::DIRECTION_Up, Gun);
    Slot->visible = true;
    AEPlayerController *Controller = (AEPlayerController *)Manager->GetController();
    magma::Material *Icon;
    if (Controller && Controller->EPawn) {
        if (Controller->eGame && Controller->eGame->ELevel && Controller->eGame->ELevel->bMultiplayerMap && Item
            && Item->bShareable) {
            Icon = ShareIcon;
        } else {
            Icon = 0;
        }
        Instance->SetMaterial("I_share", Icon);
    }
}

// CQuickInventoryPage::IsAmmoSlot
bool CQuickInventoryPage::IsAmmoSlot(magma::Widget *Widget)
{
    if (Widget) {
        for (const magma::Id *Name = AmmoSlotNames; Name < AmmoSlotNames + AMMO_SLOTS; Name++) {
            if (Widget->id == *Name)
                return true;
        }
    }
    return false;
}

// CQuickInventoryPage::HasActiveLauncher
bool CQuickInventoryPage::HasActiveLauncher(AEInventoryItem *Item)
{
    AEMainGun *Gun = Cast<AEMainGun>(Item);
    return Gun && Gun->Launcher && Gun->Launcher == Gun->ActiveAttach;
}

// CQuickInventoryPage::Open
bool CQuickInventoryPage::Open(magma::Package *InPackage)
{
    if (bOpened)
        return true;
    if (!CInventoryPage::Open(InPackage))
        return false;
    FindWidgets();
    if (!Page)
        return false;
    CursorPosition = ItemSlots(0)->content->GetAnchor();
    Page->PushWidgetHandler(CWidgetListener::Handler);
    Page->PushHandler(CPageListener::Handler);
    HideSlots();
    bOpened = true;
    return true;
}

// CQuickInventoryPage::ShowItems
bool CQuickInventoryPage::ShowItems()
{
    for (INT i = 0; i < ItemSlots.Num(); i++)
        ItemSlots(i)->visible = false;
    if (Items.Num() > 0 && Items.Num() <= ItemSlots.Num()) {
        magma::Widget *Previous = 0;
        for (INT j = 0; j < Items.Num(); j++) {
            magma::Widget *Slot = ItemSlots(j);
            SetSlot(Slot, Previous, 0, Items(j));
            Previous = Slot;
        }
        magma::Widget *First = ItemSlots(0);
        if (Previous != First) {
            First->SetNeighbor(magma::DIRECTION_Right, Previous);
            Previous->SetNeighbor(magma::DIRECTION_Left, First);
        } else {
            First->SetNeighbor(magma::DIRECTION_Left, 0);
        }
        return true;
    }
    return false;
}

// CQuickInventoryPage::ShowAmmo
bool CQuickInventoryPage::ShowAmmo()
{
    for (INT i = 0; i < AmmoSlots.Num(); i++)
        AmmoSlots(i)->visible = false;
    GunArea->visible = false;
    if (ItemIndex != -1 && Ammo.Num() > 0 && bLauncher) {
        magma::Widget *Previous = 0;
        magma::Widget *Gun = ItemSlots(ItemIndex);
        for (INT j = 0; j < Ammo.Num(); j++) {
            magma::Widget *Slot = AmmoSlots(j);
            SetSlot(Slot, Previous, Gun, Ammo(j));
            Previous = Slot;
        }
        magma::Widget *First = AmmoSlots(0);
        if (Previous != First) {
            First->SetNeighbor(magma::DIRECTION_Right, Previous);
            Previous->SetNeighbor(magma::DIRECTION_Left, First);
        } else {
            First->SetNeighbor(magma::DIRECTION_Left, 0);
        }
        Gun->SetNeighbor(magma::DIRECTION_Down, AmmoSlots(AmmoIndex));
        Gun->SetNeighbor(magma::DIRECTION_Up, AmmoSlots(AmmoIndex));
        return true;
    }
    return false;
}

// CQuickInventoryPage::EnableItems
void CQuickInventoryPage::EnableItems(bool bLauncherOnly)
{
    for (INT i = 1; i < Items.Num(); i++) {
        if (bLauncherOnly) {
            if (!HasActiveLauncher(Items(i)))
                ItemSlots(i)->SetEnabled(false);
        } else {
            ItemSlots(i)->SetEnabled(true);
        }
    }
}

// CQuickInventoryPage::OnMouseDown
bool CQuickInventoryPage::OnMouseDown(magma::Widget &Widget, const magma::MouseEvent &Event)
{
    if (bVisible)
        SelectSlot(Widget);
    Manager->bKeyHandled = true;
    return true;
}

// CQuickInventoryPage::OnMouseEnter
bool CQuickInventoryPage::OnMouseEnter(magma::Widget &Widget)
{
    bool bHandled = false;
    if (bVisible)
        bHandled = SelectSlot(Widget);
    Manager->bKeyHandled = bHandled;
    return bHandled;
}

// CQuickInventoryPage::Close
bool CQuickInventoryPage::Close()
{
    if (bOpened) {
        CInventoryPage::Close();
        NameLabel = 0;
        AmmoLabel = 0;
        ItemSlots.Empty();
        AmmoSlots.Empty();
        Items.Empty();
        Ammo.Empty();
        ItemIndex = -1;
        AmmoIndex = -1;
        bLauncher = false;
        bOpened = false;
    }
    return true;
}

// CQuickInventoryPage::ClearItems
void CQuickInventoryPage::ClearItems()
{
    Items.Empty();
    Ammo.Empty();
}

// CQuickInventoryPage::CQuickInventoryPage
CQuickInventoryPage::CQuickInventoryPage(CMenuManager *InManager)
    : CInventoryPage(InManager), bOpened(false), ItemIndex(-1), AmmoIndex(-1), bLauncher(false)
{
}

// CQuickInventoryPage::~CQuickInventoryPage
CQuickInventoryPage::~CQuickInventoryPage()
{
    Close();
}

// CQuickInventoryPage::FindWidgets
bool CQuickInventoryPage::FindWidgets()
{
    Page = (magma::Page *)FindArea(Package, "P_QuickInventory_pc");
    if (!Page)
        return false;
    NameLabel = FindChild(Page, "L_SelectedItemName");
    AmmoLabel = FindChild(Page, "L_SelectedItemAmmo");
    GunArea = FindChild(Page, "A_F2000_Selected");
    if (!NameLabel || !AmmoLabel || !GunArea)
        return false;
    char *Name = (char *)GMalloc->Malloc(64, L"new");
    for (INT i = 1; i <= ITEM_SLOTS; i++) {
        sprintf(Name, "B_SlotItem0%i", i);
        magma::Widget *Slot = (magma::Widget *)FindChild(Page, Name);
        ((magma::ButtonInst *)Slot->content)->SetTakesInput(false);
        check(Slot);
        ItemSlots.AddItem(Slot);
    }
    for (INT j = 1; j <= AMMO_SLOTS; j++) {
        sprintf(Name, "B_SlotAmmo0%i", j);
        magma::Widget *Slot = (magma::Widget *)FindChild(Page, Name);
        ((magma::ButtonInst *)Slot->content)->SetTakesInput(false);
        check(Slot);
        AmmoSlots.AddItem(Slot);
    }
    delete Name;
    if (ItemSlots.Num() != ITEM_SLOTS || AmmoSlots.Num() != AMMO_SLOTS)
        return false;
    return true;
}

// CQuickInventoryPage::SetNameText
void CQuickInventoryPage::SetNameText(AEInventoryItem *Item)
{
    FString Name = GetItemName(SelectedItem);
    AEMainGun *Gun = Cast<AEMainGun>(SelectedItem);
    if (Gun && Gun->ActiveAttach) {
        Name += L" ";
        FString AttachName(*Gun->ActiveAttach->AttachName);
        Name += Localize(*AttachName.Caps(), L"Name", L"Localization\\Equipments", 0, 0, 1);
    }
    if (NameLabel && NameLabel->content)
        ((magma::Text *)NameLabel->content)->SetText(*Name.Caps());
}

// CQuickInventoryPage::SetAmmoText
void CQuickInventoryPage::SetAmmoText(AEInventoryItem *Item)
{
    FString Text(L"");
    AEWeapon *Weapon = Cast<AEWeapon>(Item);
    if (Weapon) {
        INT ClipAmmo = 0;
        INT TotalAmmo = 0;
        Weapon->GetPrimaryAmmo(ClipAmmo, TotalAmmo);
        if (ClipAmmo >= 0 && TotalAmmo >= 0)
            Text = FString::Printf(L"%i / %i", ClipAmmo, TotalAmmo);
    } else if (Item->Category == CAT_ITEMS || Item->IsA(AESecondaryAmmo::StaticClass())) {
        Text = FString::Printf(L"%i", Item->Quantity);
    }
    if (AmmoLabel && AmmoLabel->content)
        ((magma::Text *)AmmoLabel->content)->SetText(*Text);
}

// CQuickInventoryPage::SetTexts
bool CQuickInventoryPage::SetTexts()
{
    if (!Page || ItemIndex == -1)
        return false;
    AEPlayerController *Controller = (AEPlayerController *)Manager->GetController();
    if (!Controller || !Controller->EPawn)
        return false;
    if (ShowAmmo() && !HasActiveLauncher(SelectedItem)) {
        GunArea->visible = true;
        EnableItems(true);
    } else {
        EnableItems(false);
    }
    SetNameText(SelectedItem);
    SetAmmoText(SelectedItem);
    return true;
}
