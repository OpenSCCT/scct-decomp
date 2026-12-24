// property_item.cpp -- the line of one property in a property window
//
// The names of the functions are those of Versus.
#include "tree_item.h"
#include "color_values.h"
#include "window_resources.h"
#include "../core/app_text.h"
#include "../core/compiled_out_check.h"
#include "../core/config_cache.h"
#include "../core/notify_hook.h"
#include "../object/checked_cast.h"
#include "../object/field_iterator.h"

#define VK_SHIFT 0x10
#define VK_UP 0x26
#define VK_DOWN 0x28
#define VK_ESCAPE 0x1b
#define IDC_SPLITTER ((const TCHAR *)1103)

// FPropertyItem::GetContents: the value of an array is the list it points to.
BYTE *FPropertyItem::GetContents(BYTE *Base)
{
    Base = GetBase(Base);
    if (Cast<UArrayProperty>(Property))
        Base = *(BYTE **)Base;
    return Base;
}

// FPropertyItem::GetCaption
FString FPropertyItem::GetCaption()
{
    return FString(*Name);
}

// FPropertyItem::Draw: the name left of the divider, the value right of it.
//
// FAKEMATCH: the original tests for a colour and draws the text in the else branch, without a jump. In that form
// this compiler calls FRect::operator+ for the text, which retail expands. What makes the difference is not known.
void FPropertyItem::Draw(HDC DC)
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
    SetTextColor(DC, GetTextColor(GetSelected()));
    if (ArrayIndex == -1)
        GetCaptionText(Text, *Name, DC);
    else
        appSprintf(Text, L"[%i]", ArrayIndex);
    DrawTextExX(DC, Text, appStrlen(Text), LeftRect + FRect(0, 1, 0, 0), DT_WINDOW_TEXT, 0);
    if (GetSelected())
        DrawTextExX(DC, Text, appStrlen(Text), LeftRect + FRect(1, 1, 0, 0), DT_WINDOW_TEXT, 0);

    FRect RightRect = Rect;
    RightRect.Min.X = OwnerProperties->GetDividerWidth();
    FillRect(DC, RightRect + FRect(0, 1, 0, 0), GetBackgroundBrush(0));
    RightRect.Max.X -= ButtonWidth;

    BYTE *Value = GetReadAddress(this);
    SetTextColor(DC, GetTextColor(0));
    if ((Property->ArrayDim != 1 && ArrayIndex == -1) || Cast<UArrayProperty>(Property)) {
        DrawTextExX(DC, L"...", appStrlen(L"..."), RightRect + FRect(4, 0, 0, 1), DT_WINDOW_TEXT, 0);
    } else if (Value) {
        if (!Cast<UStructProperty>(Property)
            || Cast<UStructProperty>(Property)->Struct->GetFName() != NAME_Color) {
            goto ShowText;
        } else {
            FillRect(DC, RightRect + FRect(4, 4, -4, -4), BrushBlack);
            DWORD Color = *(DWORD *)Value;
            HBRUSH Brush = CreateSolidBrush(((Color & 0xff) << 16) + ((Color >> 16) & 0xff) + (Color & 0xff00));
            FillRect(DC, RightRect + FRect(5, 5, -5, -5), Brush);
            DeleteObject(Brush);
        }
        if (0) {
        ShowText:
            Text[0] = 0;
            GetPropertyText(Text);
            DrawTextExX(DC, Text, appStrlen(Text), RightRect + FRect(4, 1, 0, 0), DT_WINDOW_TEXT, 0);
        }
    }
}

// FPropertyItem::GetPropertyText: the caption of the class a driver property names, otherwise the
// value as the property itself exports it.
void FPropertyItem::GetPropertyText(TCHAR *Text)
{
    if (Cast<UClassProperty>(Property) && !appStricmp(*Property->Category, L"Drivers")) {
        FString Value;
        FString Package;
        FString ClassName;
        GConfig->GetString(Property->GetOwnerClass()->GetPathName(), Property->GetName(), Value);
        if (Value.Split(L".", &Package, &ClassName))
            appStrcpy(Text, Localize(*ClassName, L"ClassCaption", *Package, 0, 0, 1));
        else
            appStrcpy(Text, Localize("Language", "Language", L"Core", *Value, 0, 1));
    } else {
        Property->ExportText(0, Text, GetReadAddress(this) - Property->Offset,
            GetReadAddress(this) - Property->Offset, 1);
    }
}

// FPropertyItem::GetBase
BYTE *FPropertyItem::GetBase(BYTE *Base)
{
    return Parent->GetContents(Base) + _Offset;
}

// FPropertyItem::SetFocusToItem
void FPropertyItem::SetFocusToItem()
{
    if (EditControl)
        SetFocus(*EditControl);
    else if (TrackControl)
        SetFocus(*TrackControl);
    else if (ComboControl)
        SetFocus(*ComboControl);
}

// FPropertyItem::OnItemDoubleClick
void FPropertyItem::OnItemDoubleClick()
{
    Advance();
    ToggleExpansion();
}

// FPropertyItem::SnoopChar: Enter steps to the next choice, Escape shows the stored value again.
void FPropertyItem::SnoopChar(WWindow *Window, INT Char)
{
    if (Char == VK_RETURN) {
        if (EditInline) {
            PostMessageX(OwnerProperties->List, WM_KEYDOWN,
                (GetKeyState(VK_SHIFT) & 0x8000) ? VK_UP : VK_DOWN, 0);
            return;
        }
        Advance();
    } else if (Char == VK_ESCAPE) {
        SendToControl();
    }
    FTreeItem::SnoopChar(Window, Char);
}

// FPropertyItem::Advance: steps through the choices of a list.
void FPropertyItem::Advance()
{
    if (ComboControl && ComboControl->GetCurrent() >= 0) {
        ComboControl->SetCurrent((ComboControl->GetCurrent() + 1) % ComboControl->GetCount());
        ComboChanged = 1;
    }
    ReceiveFromControl();
    SendToControl();
    Redraw();
}

// FPropertyItem::SetCursor: a splitter cursor over the line between name and value.
UBOOL FPropertyItem::SetCursor()
{
    FPoint Place = OwnerProperties->GetCursorPos() - GetRect().Min;
    Place.X -= OwnerProperties->GetDividerWidth();
    if (Abs(Place.X) <= 2) {
        ::SetCursor(LoadCursorX(hInstanceWindow, IDC_SPLITTER));
        return 1;
    }
    return 0;
}

// FPropertyItem::OnItemLeftMouseDown: a press on the line between name and value drags it.
void FPropertyItem::OnItemLeftMouseDown(FPoint Point)
{
    Point = OwnerProperties->GetCursorPos() - GetRect().Min;
    Point.X -= OwnerProperties->GetDividerWidth();
    if (Abs(Point.X) <= 2) {
        OwnerProperties->BeginSplitterDrag();
        throw (TCHAR *)L"NoRoute";
    }
    FTreeItem::OnItemLeftMouseDown(Point);
}

// FPropertyItem::ReceiveFromControl: stores what was typed or chosen.
void FPropertyItem::ReceiveFromControl()
{
    if (EditControl) {
        if (EditControl->GetModify()) {
            SetValue(*EditControl->GetText());
            if (EditInline)
                Collapse();
        }
    } else if (ComboControl) {
        if (ComboChanged)
            SetValue(*ComboControl->GetString(ComboControl->GetCurrent()));
        ComboChanged = 0;
    }
}

// FPropertyItem::OnComboSelectionEndOk: takes the choice, shows it and draws the line again.
void FPropertyItem::OnComboSelectionEndOk()
{
    ComboChanged = 1;
    ReceiveFromControl();
    SendToControl();
    Redraw();
}

// FPropertyItem::OnTrackBarThumbTrack: the text follows the track bar.
void FPropertyItem::OnTrackBarThumbTrack()
{
    if (TrackControl && EditControl) {
        TCHAR Text[256];
        appSprintf(Text, L"%i", TrackControl->GetPos());
        EditControl->SetText(Text);
        EditControl->SetModify(1);
        UpdateWindow(*EditControl);
    }
}

// FPropertyItem::OnChooseColor: the colour dialog opens on the property's colour, and its
// choice becomes the property's value.
void FPropertyItem::OnChooseColor()
{
    static DWORD CustomColors[16];
    DWORD *Address = (DWORD *)GetReadAddress(this);
    DWORD OldColor = Address ? *Address : 0;
    CHOOSECOLORA Choose;
    appMemzero(&Choose, sizeof(Choose));
    Choose.lStructSize = sizeof(Choose);
    Choose.hwndOwner = OwnerProperties->List;
    Choose.lpCustColors = CustomColors;
    Choose.rgbResult = RGB(((FColor *)&OldColor)->R, ((FColor *)&OldColor)->G, ((FColor *)&OldColor)->B);
    Choose.Flags = CC_FULLOPEN | CC_RGBINIT;
    if (ChooseColorA(&Choose) == 1) {
        TCHAR Text[256];
        appSprintf(Text, L"(R=%i,G=%i,B=%i)", GetRValue(Choose.rgbResult), GetGValue(Choose.rgbResult),
            GetBValue(Choose.rgbResult));
        SetValue(Text);
        InvalidateRect(OwnerProperties->List, 0, 0);
        UpdateWindow(OwnerProperties->List);
    }
    Collapse();
    Redraw();
}

// FPropertyItem::OnUseColor
void FPropertyItem::OnUseColor()
{
    if (OwnerProperties->NotifyHook)
        OwnerProperties->NotifyHook->NotifyExec(OwnerProperties, L"USECOLOR");
    Collapse();
    Redraw();
}

// FPropertyItem::OnFindActor
void FPropertyItem::OnFindActor()
{
    if (OwnerProperties->NotifyHook)
        OwnerProperties->NotifyHook->NotifyExec(OwnerProperties, L"FINDACTOR");
    Collapse();
    Redraw();
}

// FPropertyItem::OnClear
void FPropertyItem::OnClear()
{
    SetValue(L"None");
    Redraw();
    if (EditInline) {
        Collapse();
        Expand();
    }
}

// FPropertyItem::OnBrowse
void FPropertyItem::OnBrowse()
{
    TCHAR Command[256];
    UObjectProperty *ObjectProperty = Cast<UObjectProperty>(Property);
    appSprintf(Command, L"BROWSECLASS CLASS=%s",
        ObjectProperty->PropertyClass ? ObjectProperty->PropertyClass->GetName() : L"Texture");
    if (OwnerProperties->NotifyHook)
        OwnerProperties->NotifyHook->NotifyExec(OwnerProperties, Command);
    Redraw();
}

// FPropertyItem::OnUseCurrent
void FPropertyItem::OnUseCurrent()
{
    TCHAR Command[256];
    UObjectProperty *ObjectProperty = Cast<UObjectProperty>(Property);
    appSprintf(Command, L"USECURRENT CLASS=%s",
        ObjectProperty->PropertyClass ? ObjectProperty->PropertyClass->GetName() : L"Texture");
    if (OwnerProperties->NotifyHook)
        OwnerProperties->NotifyHook->NotifyExec(OwnerProperties, Command);
    Redraw();
    if (EditInline) {
        Collapse();
        Expand();
        if (Children.Num())
            Children(0)->Expand();
    }
}

// FPropertyItem::OnTrackBarThumbPosition: takes the value the track bar was left at.
void FPropertyItem::OnTrackBarThumbPosition()
{
    OnTrackBarThumbTrack();
    ReceiveFromControl();
    if (EditControl) {
        SetFocus(*EditControl);
        EditControl->SetSelection(0, EditControl->GetText().Len());
        Redraw();
    }
}

// FPropertyItem::OnArrayEmpty: empties the array of every chosen object.
void FPropertyItem::OnArrayEmpty()
{
    INT Index = 0;
    FArray *Array;
    while ((Array = (FArray *)GetReadAddress(this, Index, 1)) != 0) {
        UArrayProperty *ArrayProperty = Cast<UArrayProperty>(Property);
        Collapse();
        Array->ArrayNum = 0;
        Array->ArrayMax = 0;
        Array->Resize(ArrayProperty->Inner->ElementSize);
        Expand();
        NotifyChange();
        if (Parent->OwnerProperties->NotifyHook)
            Parent->OwnerProperties->NotifyHook->NotifyExec(0, L"ARRAYCHANGED");
        Index++;
    }
}

// FPropertyItem::OnArrayAdd: adds an element to the array of every chosen object.
void FPropertyItem::OnArrayAdd()
{
    INT Index = 0;
    FArray *Array;
    while ((Array = (FArray *)GetReadAddress(this, Index, 1)) != 0) {
        UArrayProperty *ArrayProperty = CastChecked<UArrayProperty>(Property);
        Collapse();
        Array->AddZeroed(ArrayProperty->Inner->ElementSize, 1);
        Expand();
        NotifyChange();
        Index++;
    }
}

// FPropertyItem::OnArrayDelete: takes this element out.
void FPropertyItem::OnArrayDelete()
{
    INT Index = 0;
    TArray<FArray *> Arrays;
    FArray *Array = (FArray *)GetReadAddress(Parent, Index, 1);
    do {
        Arrays(Arrays.Add()) = Array;
        Array = (FArray *)GetReadAddress(Parent, ++Index, 1);
    } while (Array);

    FTreeItem *ArrayItem = Parent;
    UProperty *ElementProperty = Property;
    INT ElementIndex = ArrayIndex;
    for (INT i = 0; i < Arrays.Num(); i++) {
        ArrayItem->Collapse();
        Arrays(i)->Remove(ElementIndex, 1, ElementProperty->GetSize());
        ArrayItem->Expand();
        ArrayItem->NotifyChange();
        if (ArrayItem->OwnerProperties->NotifyHook)
            ArrayItem->OwnerProperties->NotifyHook->NotifyExec(0, L"ARRAYCHANGED");
    }
    Arrays.ArrayNum = 0;
    Arrays.ArrayMax = 0;
    Arrays.Resize(sizeof(FArray *));
}

// FPropertyItem::Expand: a line for each element of an array, each member of a structure or for the object that
// the property refers to.
void FPropertyItem::Expand()
{
    if (Property->ArrayDim > 1 && ArrayIndex == -1) {
        Sorted = 0;
        for (INT i = 0; i < Property->ArrayDim; i++)
            Children.AddItem(new(L"FPropertyItem") FPropertyItem(OwnerProperties, this, Property, Name,
                i * Property->ElementSize, i, 666));
    } else if (UArrayProperty *ArrayProperty = Cast<UArrayProperty>(Property)) {
        Sorted = 0;
        FArray *Array = (FArray *)GetReadAddress(this);
        if (Array)
            for (INT i = 0; i < Array->Num(); i++)
                Children.AddItem(new(L"FPropertyItem") FPropertyItem(OwnerProperties, this, ArrayProperty->Inner,
                    Name, i * ArrayProperty->Inner->ElementSize, i, 666));
    } else if (UStructProperty *StructProperty = Cast<UStructProperty>(Property)) {
        check(StructProperty->Struct);
        for (TFieldIterator<UProperty> It(StructProperty->Struct); It; ++It)
            if (AcceptFlags(It->PropertyFlags))
                Children.AddItem(new(L"FPropertyItem") FPropertyItem(OwnerProperties, this, *It, It->GetFName(),
                    It->Offset, -1, 666));
    } else if (UObjectProperty *ObjectProperty = Cast<UObjectProperty>(Property)) {
        UObject *Object = *(UObject **)GetReadAddress(this);
        if (Object) {
            FObjectsItem *Item = new(L"FObjectsItem") FObjectsItem(OwnerProperties, this, CPF_Edit,
                Object->GetFullName(), 1, EditInlineNotify);
            Item->SetObjects(&Object, 1, 0);
            Children.AddItem(Item);
        } else {
            Children.AddItem(new(L"FNewObjectItem") FNewObjectItem(OwnerProperties, this, ObjectProperty));
        }
    }
    FTreeItem::Expand();
}
