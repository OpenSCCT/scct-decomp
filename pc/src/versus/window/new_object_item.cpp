// new_object_item.cpp -- what the line that offers a new object does with its choice
#include "property_items.h"
#include "../lib/crt/kept_text.h"
#include "window_globals.h"
#include "property_sort.h"

inline void *__cdecl operator new(unsigned int Size) { return GMalloc->Malloc(Size, L"new"); }

// FRect::operator+, as in math/rect_add.cpp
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
    ComboControl->OpenWindow(0, 1);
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

// FNewObjectItem::OnItemKillFocus: remembers the chosen class.
void FNewObjectItem::OnItemKillFocus(UBOOL bAbort)
{
    if (!bAbort)
        ClassName = ComboControl->GetString(ComboControl->GetCurrent());
    delete ComboControl;
    ComboControl = 0;
    delete HolderControl;
    HolderControl = 0;
    FHeaderItem::OnItemKillFocus(bAbort);
}

// The class last chosen in such a line; the name is ours.

// FNewObjectItem::OnComboSelectionEndCancel: goes back to the class that was chosen before.
void FNewObjectItem::OnComboSelectionEndCancel()
{
    INT Index = ComboControl->FindString(*ClassName);
    ComboControl->SetCurrent(Index >= 0 ? Index : 0);
}

// FNewObjectItem::OnComboSelectionEndOk
void FNewObjectItem::OnComboSelectionEndOk()
{
    ClassName = ComboControl->GetString(ComboControl->GetCurrent());
    GLastNewObjectClass = ClassName;
    Redraw();
}

// FNewObjectItem::OnNew: asks the owner of the window to make the object.
void FNewObjectItem::OnNew()
{
    UObject *Outer = GetParentObject();
    if (OwnerProperties->NotifyHook)
        OwnerProperties->NotifyHook->NotifyExec(Parent,
            *FString::Printf(L"NEWOBJECT CLASS=%s PARENT=%s", *ClassName, Outer->GetPathName()));
    FTreeItem *PropertyLine = Parent;
    PropertyLine->Collapse();
    PropertyLine->Expand();
    PropertyLine->Children(0)->Expand();
}

// FNewObjectItem::Draw: the word "New" left of the divider, the class chosen right of it.
void FNewObjectItem::Draw(HDC DC)
{
    FRect Rect = GetRect();
    TCHAR Text[4096];

    FillRect(DC, Rect, BrushGrayA0Alternate);

    FRect LeftRect = Rect;
    LeftRect.Max.X = OwnerProperties->GetDividerWidth();
    FillRect(DC, LeftRect + FRect(0, 1 - GetSelected(), -1, 0),
        GetBackgroundBrush(GetSelected()));
    LeftRect.Min.X += GetIndentPixels(1);
    DrawTreeLines(DC, Rect, 0);
    SetBkMode(DC, TRANSPARENT);
    appStrcpy(Text, L"New");
    SetTextColor(DC, GetTextColor(GetSelected()));
    DrawTextExX(DC, Text, appStrlen(Text), LeftRect + FRect(0, 1, 0, 0),
        DT_WINDOW_TEXT, 0);

    FRect RightRect = Rect;
    RightRect.Min.X = OwnerProperties->GetDividerWidth();
    FillRect(DC, RightRect + FRect(0, 1, 0, 0), GetBackgroundBrush(0));
    RightRect.Max.X -= ButtonWidth;
    SetTextColor(DC, GetTextColor(0));
    DrawTextExX(DC, (TCHAR *)*ClassName, ClassName.Len(),
        RightRect + FRect(4, 1, 0, 0), DT_WINDOW_TEXT, 0);
}

// The original is the literal L"", which the executable keeps in its zero-filled data. The name is
// ours.

// FNewObjectItem::GetCaption
FString FNewObjectItem::GetCaption()
{
    return FString(NewObjectItemCaption);
}

// The class last chosen for a new object; the name is ours.

// FNewObjectItem::FNewObjectItem: offers the class chosen last time when it fits, otherwise the
// first class that can be made.
FNewObjectItem::FNewObjectItem(WPropertiesBase *InOwnerProperties, FTreeItem *InParent,
    UObjectProperty *InProperty)
    : FHeaderItem(InOwnerProperties, InParent, 0), Property(InProperty), ComboControl(0),
      HolderControl(0)
{
    UBOOL bLastFits = 0;
    UBOOL bNamed = 0;
    if ((Property->PropertyClass->ClassFlags & CLASS_Abstract)
        || !(Property->PropertyClass->ClassFlags & CLASS_EditInlineNew)) {
        TArray<UClass *> Classes;
        for (TObjectIterator<UClass> It; It; ++It)
            if (It->IsChildOf(Property->PropertyClass) && (It->ClassFlags & CLASS_EditInlineNew)
                && !(It->ClassFlags & CLASS_Abstract))
                Classes.AddItem(*It);
        Sort(&Classes(0), Classes.Num());
        for (INT i = 0; i < Classes.Num(); i++) {
            if (!bNamed) {
                ClassName = Classes(i)->GetName();
                bNamed = 1;
            }
            if (GLastNewObjectClass == Classes(i)->GetName())
                bLastFits = 1;
        }
    }
    if (bLastFits)
        ClassName = GLastNewObjectClass;
    else if (!bNamed)
        ClassName = Property->PropertyClass->GetName();
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);

void Driver_NewObjectFocus(FNewObjectItem *Item)
{
    Escape(&GMalloc);
    Item->FNewObjectItem::OnItemSetFocus();
}

// Scaffolding for the link, not part of the unit.
inline void *operator new(unsigned int, void *Mem) { return Mem; }

void Driver_1e7c0(void **Mem, WPropertiesBase *Owner, FTreeItem **Items,
    UObjectProperty **Properties)
{
    Escape(&GMalloc);
    new (Mem[0]) FNewObjectItem(Owner, Items[0], Properties[0]);
    new (Mem[1]) FNewObjectItem(Owner, Items[1], Properties[1]);
}

// Scaffolding for the link, not part of the unit.
void Driver_1ea60(FNewObjectItem **Items)
{
    Items[0]->FNewObjectItem::~FNewObjectItem();
    Items[1]->FNewObjectItem::~FNewObjectItem();
}
