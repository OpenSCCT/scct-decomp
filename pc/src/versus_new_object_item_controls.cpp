// versus_new_object_item_controls.cpp -- the controls of the line that offers a new object
//
// The function of versus_new_object_item_focus.cpp, with the allocation written as the plain new
// that the clean-up code shows: it releases the control through operator delete(void *) and passes
// no tag.
#include "versus_property_items.h"
#include "versus_property_sort.h"

inline void *__cdecl operator new(unsigned int Size) { return GMalloc->Malloc(Size, L"new"); }

// FRect::operator+, a unit of versus_rect_add.cpp. The compiler expands it here.
inline FRect FRect::operator+(const FRect &R) const
{
    return FRect(Min + R.Min, Max + R.Max);
}

// FNewObjectItem::OnItemSetFocus: a button that makes the object, and a list of the classes the
// property accepts.
void FNewObjectItem::OnItemSetFocus()
{
    FHeaderItem::OnItemSetFocus();
    AddButton(L"New", FDelegate(this, (TDelegate)&FNewObjectItem::OnNew));

    FRect Rect = GetRect() + FRect(0, 0, -1 - ButtonWidth, -1);
    Rect.Min.X = OwnerProperties->GetDividerWidth();

    HolderControl = new WLabel(&OwnerProperties->List);
    HolderControl->Snoop = static_cast<FControlSnoop *>(this);
    HolderControl->OpenWindow(0);
    FRect HolderRect =
        FRect(Max(Rect.Min.X, Rect.Max.X - 20), Rect.Min.Y, Rect.Max.X, Rect.Max.Y)
        + FRect(0, 0, 0, 1);
    HolderControl->MoveWindow(HolderRect, 0);

    FRect ComboRect = Rect + FRect(-2, -6, -2, 0);
    ComboControl = new WComboBox(HolderControl);
    ComboControl->Snoop = static_cast<FControlSnoop *>(this);
    ComboControl->SelectionEndOkDelegate =
        FDelegate(this, (TDelegate)&FNewObjectItem::OnComboSelectionEndOk);
    ComboControl->SelectionEndCancelDelegate =
        FDelegate(this, (TDelegate)&FNewObjectItem::OnComboSelectionEndCancel);
    ComboControl->OpenWindow(0);
    ComboControl->MoveWindow(FRect(ComboRect.Min - HolderRect.Min, ComboRect.Max - HolderRect.Min),
        1);

    for (TObjectIterator<UClass> It; It; ++It)
        if (It->IsChildOf(Property->PropertyClass) && (It->ClassFlags & CLASS_EditInlineNew)
            && !(It->ClassFlags & CLASS_Abstract))
            ComboControl->AddString(It->GetName());

    INT Index = ComboControl->FindString(*ClassName);
    ComboControl->SetCurrent(Index >= 0 ? Index : 0);
    ComboControl->Show(1);
    HolderControl->Show(1);
    SetFocus(*ComboControl);
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_NewObjectFocus(FNewObjectItem *Item)
{
    Escape(&GMalloc);
    Item->FNewObjectItem::OnItemSetFocus();
}
