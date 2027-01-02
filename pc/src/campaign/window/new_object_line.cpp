// new_object_line.cpp -- the line that offers a new object for a property: how it starts and how it is drawn
//
// The names of the functions are those of Versus. FNewObjectItem is the allocation tag of the class.
#include "tree_item.h"
#include "window_resources.h"
#include "../core/app_text.h"
#include "../core/compiled_out_check.h"
#include "../object/object_iterator.h"

#define CLASS_EditInlineNew 0x1000      // the name follows Versus

// FHeaderItem::FHeaderItem, which the constructor below expands. The function of its own stands in header_item.cpp.
inline FHeaderItem::FHeaderItem(WPropertiesBase *InOwnerProperties, FTreeItem *InParent, UBOOL InExpandable)
    : FTreeItem(InOwnerProperties, InParent, InExpandable)
{
}

// UObject::GetName, which the constructor expands. The function of its own stands in class.cpp.
inline const TCHAR *UObject::GetName() const
{
    return *Name;
}

// FNewObjectItem::FNewObjectItem: offers the class of the property, or the first one below it that can be made
FNewObjectItem::FNewObjectItem(WPropertiesBase *InOwnerProperties, FTreeItem *InParent, UObjectProperty *InProperty)
    : FHeaderItem(InOwnerProperties, InParent, 0), Property(InProperty), ComboControl(0), HolderControl(0)
{
    check(Property);
    if ((Property->PropertyClass->ClassFlags & CLASS_Abstract)
        || !(Property->PropertyClass->ClassFlags & CLASS_EditInlineNew)) {
        for (TObjectIterator<UClass> It; It; ++It) {
            if (It->IsChildOf(Property->PropertyClass) && (It->ClassFlags & CLASS_EditInlineNew)
                && !(It->ClassFlags & CLASS_Abstract)) {
                ClassName = It->GetName();
                return;
            }}
    }
    ClassName = Property->PropertyClass->GetName();
}

// FNewObjectItem::Draw: the word "New" left of the divider, the class chosen right of it
void FNewObjectItem::Draw(HDC DC)
{
    FRect Rect = GetRect();
    TCHAR Text[4096];

    FillRect(DC, Rect, BrushGrayA0Alternate);

    FRect LeftRect = Rect;
    LeftRect.Max.X = OwnerProperties->GetDividerWidth();
    FillRect(DC, LeftRect + FRect(0, 1 - GetSelected(), -1, 0), GetBackgroundBrush(GetSelected()));
    LeftRect.Min.X += GetIndentPixels(1);
    DrawTreeLines(DC, Rect, 0);
    SetBkMode(DC, TRANSPARENT);
    appStrcpy(Text, LocalizeGeneral("New", GPackage, 0));
    SetTextColor(DC, GetTextColor(GetSelected()));
    DrawTextExX(DC, Text, appStrlen(Text), LeftRect + FRect(0, 1, 0, 0), DT_WINDOW_TEXT, 0);

    FRect RightRect = Rect;
    RightRect.Min.X = OwnerProperties->GetDividerWidth();
    FillRect(DC, RightRect + FRect(0, 1, 0, 0), GetBackgroundBrush(0));
    RightRect.Max.X -= ButtonWidth;
    SetTextColor(DC, GetTextColor(0));
    DrawTextExX(DC, (TCHAR *)*ClassName, ClassName.Len(), RightRect + FRect(4, 1, 0, 0), DT_WINDOW_TEXT, 0);
}
