// property_item.cpp -- how property lines sort, and the calls they hand on
//
// The high half of a sort index is the kind of the line, the low half its place within the kind.
#include "property_item_order.h"
#include "property_items.h"
#include "../core/app_memzero.h"
#include "../math/core_math.h"
#include "window_globals.h"

typedef DWORD COLORREF;

struct tagCHOOSECOLORW {
    DWORD lStructSize;
    HWND hwndOwner;
    HWND hInstance;
    COLORREF rgbResult;
    COLORREF *lpCustColors;
    DWORD Flags;
    LONG lCustData;
    void *lpfnHook;
    const TCHAR *lpTemplateName;
};

#define CC_RGBINIT 0x0001
#define CC_FULLOPEN 0x0002

#define RGB(r, g, b) \
    ((COLORREF)(((BYTE)(r) | ((_WORD)((BYTE)(g)) << 8)) | (((DWORD)(BYTE)(b)) << 16)))

#define GetRValue(rgb) ((BYTE)(rgb))
#define GetGValue(rgb) ((BYTE)(((_WORD)(rgb)) >> 8))
#define GetBValue(rgb) ((BYTE)((rgb) >> 16))
extern "C" __declspec(dllimport) INT __stdcall ChooseColorW(tagCHOOSECOLORW *Choose);
extern "C" double __cdecl sqrt(double Value);
#pragma intrinsic(sqrt)
#define CPF_Edit 1

// operator new
inline void *operator new(unsigned int Size, const TCHAR *Tag)
{
    return GMalloc->Malloc(Size, Tag);
}

#define WM_KEYDOWN 0x0100
#define VK_RETURN 0x0d
#define VK_ESCAPE 0x1b
#define VK_SHIFT 0x10
#define VK_UP 0x26
#define VK_DOWN 0x28

extern "C" {
__declspec(dllimport) short __stdcall GetKeyState(INT Key);
__declspec(dllimport) INT __stdcall PostMessageW(HWND Window, UINT Message, UINT wParam,
    LONG lParam);
}

// FTreeItem::SnoopChar: Enter opens and closes the item.
inline void FTreeItem::SnoopChar(WWindow *Window, INT Char)
{
    if (Char == VK_RETURN && Expandable)
        ToggleExpansion();
}

TCHAR *appFromAnsi(const ANSICHAR *Str, TCHAR *UCh = 0);

const TCHAR *Localize(const TCHAR *Section, const TCHAR *Key, const TCHAR *Package,
    const TCHAR *LangExt = 0, UBOOL bOptional = 0);

// Localize, with a narrow section and key
inline const TCHAR *Localize(const ANSICHAR *Section, const ANSICHAR *Key, const TCHAR *Package,
    const TCHAR *LangExt = 0, UBOOL bOptional = 0)
{
    return Localize(appFromAnsi(Section), appFromAnsi(Key), Package, LangExt, bOptional);
}

// FTreeItem::GetStates: a line has the states of the line it hangs from.
void FTreeItem::GetStates(TArray<FName> &Names)
{
    if (Parent)
        Parent->GetStates(Names);
}

// FTreeItem::GetParentObject
UObject *FTreeItem::GetParentObject()
{
    return Parent->GetParentObject();
}

// FPropertyItem::SortIndex: by the name index of the property.
QWORD FPropertyItem::SortIndex()
{
    return (QWORD)Name.Index + ((QWORD)1 << 32);
}

// FPropertyItem::GetContents: the value of an array is the list it points to.
BYTE *FPropertyItem::GetContents(BYTE *Base)
{
    Base = GetBase(Base);
    if (Cast<UArrayProperty>(Property))
        Base = *(BYTE **)Base;
    return Base;
}

// FPropertyItem::GetPropertyText: the caption of the class a driver property names, otherwise the
// value as the property itself exports it.
__declspec(noinline) void FPropertyItem::GetPropertyText(TCHAR *Text)
{
    if (Cast<UClassProperty>(Property) && !appStricmp(*Property->Category, L"Drivers")) {
        FString Value;
        FString Package;
        FString ClassName;
        const TCHAR *Configured =
            GConfig->GetStr(Property->GetOwnerClass()->GetPathName(), 0, *Property->GetFName(), 0);
        if (Configured)
            Value = Configured;
        if (Value.Split(L".", &Package, &ClassName))
            appStrcpy(Text, Localize(*ClassName, L"ClassCaption", *Package));
        else
            appStrcpy(Text, Localize("Language", "Language", L"Core", *Value));
    } else if (GetReadAddress(this)) {
        Property->ExportText(0, Text, GetReadAddress(this) - Property->Offset,
            GetReadAddress(this) - Property->Offset, 1);
    } else {
        appStrcpy(Text, L"");
    }
}

// FPropertyItem::OnItemDoubleClick
void FPropertyItem::OnItemDoubleClick()
{
    Advance();
}

// FPropertyItem::OnItemKillFocus: takes the value from the control unless told to abandon it.
void FPropertyItem::OnItemKillFocus(UBOOL bAbort)
{
    if (!bAbort)
        ReceiveFromControl();
    delete EditControl;
    EditControl = 0;
    delete TrackControl;
    TrackControl = 0;
    delete ComboControl;
    ComboControl = 0;
    delete HolderControl;
    HolderControl = 0;
    FTreeItem::OnItemKillFocus(bAbort);
}

// FPropertyItem::SnoopChar: Enter steps to the next choice or, in an inline object, moves the
// selection; Escape goes to SendToControl.
void FPropertyItem::SnoopChar(WWindow *Window, INT Char)
{
    if (Char == VK_RETURN) {
        if (EditInline) {
            PostMessageW(OwnerProperties->List, WM_KEYDOWN,
                (GetKeyState(VK_SHIFT) & 0x8000) ? VK_UP : VK_DOWN, 0);
            return;
        }
        Advance();
    } else if (Char == VK_ESCAPE) {
        SendToControl();
    }
    FTreeItem::SnoopChar(Window, Char);
}

// FPropertyItem::OnComboSelectionEndCancel: shows the property's value again.
void FPropertyItem::OnComboSelectionEndCancel()
{
    SendToControl();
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
    DWORD *Address = (DWORD *)GetReadAddress(this, 0);
    DWORD OldColor = Address ? *Address : 0;
    tagCHOOSECOLORW Choose;
    appMemzero(&Choose, sizeof(Choose));
    Choose.lStructSize = sizeof(Choose);
    Choose.hwndOwner = OwnerProperties->List;
    Choose.lpCustColors = CustomColors;
    Choose.rgbResult = RGB(((FColor *)&OldColor)->R, ((FColor *)&OldColor)->G,
        ((FColor *)&OldColor)->B);
    Choose.Flags = CC_FULLOPEN | CC_RGBINIT;
    if (ChooseColorW(&Choose) == 1) {
        TCHAR Text[256];
        appSprintf(Text, L"(R=%i,G=%i,B=%i)", GetRValue(Choose.rgbResult),
            GetGValue(Choose.rgbResult), GetBValue(Choose.rgbResult));
        SetValue(Text);
        InvalidateRect(OwnerProperties->List, 0, 0);
        UpdateWindow(OwnerProperties->List);
    }
    Collapse();
    Redraw();
}

// FPropertyItem::OnArrayAdd: adds an element, opens its line and moves the focus to it.
void FPropertyItem::OnArrayAdd()
{
    FArray *Array = (FArray *)GetReadAddress(this, 1);
    if (Array) {
        UArrayProperty *ArrayProperty = (UArrayProperty *)Property;
        Collapse();
        Array->AddZeroed(ArrayProperty->Inner->ElementSize, 1);
        Expand();
        NotifyChange();
        OwnerProperties->List.SetCurrent(OwnerProperties->List.FindItem(this) + Array->ArrayNum, 1);
        if (Children.Num()) {
            FTreeItem *Element = Children(Children.Num() - 1);
            if (Element->Expandable)
                Element->Expand();
        }
        OwnerProperties->SetItemFocus(1);
    }
}

// FPropertyItem::OnArrayEmpty
void FPropertyItem::OnArrayEmpty()
{
    TArray<BYTE> *Array = (TArray<BYTE> *)GetReadAddress(this, 1);
    if (Array) {
        Collapse();
        Array->Empty();
        Expand();
        NotifyChange();
    }
}

// FPropertyItem::OnArrayInsert: puts an empty element before this one.
void FPropertyItem::OnArrayInsert()
{
    FArray *Array = (FArray *)GetReadAddress(Parent, 1);
    if (Array) {
        Array->Insert(ArrayIndex, 1, Property->GetSize());
        appMemzero((BYTE *)Array->Data + ArrayIndex * Property->GetSize(), Property->GetSize());
        FTreeItem *ArrayItem = Parent;
        ArrayItem->Collapse();
        ArrayItem->Expand();
        ArrayItem->NotifyChange();
    }
}

// FPropertyItem::OnArrayDelete: takes this element out.
void FPropertyItem::OnArrayDelete()
{
    FArray *Array = (FArray *)GetReadAddress(Parent, 1);
    if (Array) {
        UProperty *ElementProperty = Property;
        FTreeItem *ArrayItem = Parent;
        INT Index = ArrayIndex;
        ArrayItem->Collapse();
        Array->Remove(Index, 1, ElementProperty->GetSize());
        ArrayItem->Expand();
        ArrayItem->NotifyChange();
    }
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

// FPropertyItem::Advance: a double click steps through the choices of a list.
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

// FCategoryItem::SortIndex: by the category's name index.
QWORD FCategoryItem::SortIndex()
{
    return (QWORD)Category.Index + ((QWORD)2 << 32);
}

// FNewObjectItem::SortIndex
QWORD FNewObjectItem::SortIndex()
{
    return (QWORD)this + ((QWORD)4 << 32);
}

// WProperties::OnDoubleClick
void WProperties::OnDoubleClick()
{
    if (FocusItem)
        FocusItem->OnItemDoubleClick();
}

// WProperties::OnSelectionChange
void WProperties::OnSelectionChange()
{
    SetItemFocus(1);
}

// WProperties::GetDividerWidth
INT WProperties::GetDividerWidth()
{
    return DividerWidth;
}

// FPropertyItemBase::SortIndex: by the class.
QWORD FPropertyItemBase::SortIndex()
{
    return (QWORD)BaseClass + 4;
}

// FTreeItem::Eval: the value of an equation whose parentheses pair up, otherwise zero.
UBOOL FTreeItem::Eval(FString Str, FLOAT *pResult)
{
    INT NumParens = 0;
    for (INT i = 0; i < Str.Len(); i++) {
        if (Str.Mid(i, 1) == L"(")
            NumParens++;
        if (Str.Mid(i, 1) == L")")
            NumParens--;
    }

    FLOAT Result;
    if (NumParens || !SubEval(&Str, &Result, 0))
        Result = 0;
    *pResult = Result;
    return 1;
}

// FTreeItem::SubEval: reads one operand, then every operator that binds at least as tightly
// as Precedence.
UBOOL FTreeItem::SubEval(FString *pStr, FLOAT *pResult, INT Precedence)
{
    FString Op;
    FLOAT V, W;
    V = W = 0;

    Op = GrabChar(pStr);
    if ((appStricmp(*Op, L"0") >= 0 && appStricmp(*Op, L"9") <= 0) || !appStricmp(*Op, L".")) {
        V = 0;
        while (appStricmp(*Op, L"0") >= 0 && appStricmp(*Op, L"9") <= 0) {
            V = V * 10 + Val(Op);
            Op = GrabChar(pStr);
        }
        if (!appStricmp(*Op, L".")) {
            FLOAT Place = 0.1f;
            Op = GrabChar(pStr);
            while (appStricmp(*Op, L"0") >= 0 && appStricmp(*Op, L"9") <= 0) {
                V = V + Place * Val(Op);
                Place = Place * 0.1f;
                Op = GrabChar(pStr);
            }
        }
    } else if (!appStricmp(*Op, L"(")) {
        if (!SubEval(pStr, &V, 0))
            return 0;
        Op = GrabChar(pStr);
    } else if (!appStricmp(*Op, L"-")) {
        if (!SubEval(pStr, &V, 1000))
            return 0;
        V = -V;
        Op = GrabChar(pStr);
    } else if (!appStricmp(*Op, L"+")) {
        if (!SubEval(pStr, &V, 1000))
            return 0;
        Op = GrabChar(pStr);
    } else if (Op == L"@") {
        if (!SubEval(pStr, &V, 1000))
            return 0;
        if (V < 0)
            return 0;
        V = appSqrt(V);
        Op = GrabChar(pStr);
    } else {
        return 0;
    }

NextOperator:
    if (!appStricmp(*Op, L"")) {
        *pResult = V;
        return 1;
    } else if (!appStricmp(*Op, L")")) {
        // The text was meant to be joined to the parenthesis. FString turns into a truth value
        // here, so the sum steps past the parenthesis instead.
        *pStr = L")" + (pStr->Num() != 0);
        *pResult = V;
        return 1;
    } else if (!appStricmp(*Op, L"+")) {
        if (Precedence > 1) {
            *pResult = V;
            *pStr = Op + *pStr;
            return 1;
        } else if (SubEval(pStr, &W, 2)) {
            V = V + W;
            Op = GrabChar(pStr);
            goto NextOperator;
        }
    } else if (!appStricmp(*Op, L"-")) {
        if (Precedence > 1) {
            *pResult = V;
            *pStr = Op + *pStr;
            return 1;
        } else if (SubEval(pStr, &W, 2)) {
            V = V - W;
            Op = GrabChar(pStr);
            goto NextOperator;
        }
    } else if (!appStricmp(*Op, L"/")) {
        if (Precedence > 2) {
            *pResult = V;
            *pStr = Op + *pStr;
            return 1;
        } else if (SubEval(pStr, &W, 3)) {
            if (W == 0)
                return 0;
            V = V / W;
            Op = GrabChar(pStr);
            goto NextOperator;
        }
    } else if (!appStricmp(*Op, L"%")) {
        if (Precedence > 2) {
            *pResult = V;
            *pStr = Op + *pStr;
            return 1;
        } else if (SubEval(pStr, &W, 3)) {
            if (W == 0)
                return 0;
            V = (INT)V % (INT)W;
            Op = GrabChar(pStr);
            goto NextOperator;
        }
    } else if (!appStricmp(*Op, L"*")) {
        if (Precedence > 3) {
            *pResult = V;
            *pStr = Op + *pStr;
            return 1;
        } else if (SubEval(pStr, &W, 4)) {
            V = V * W;
            Op = GrabChar(pStr);
            goto NextOperator;
        }
    }
    *pResult = V;
    return 1;
}

// FTreeItem::GrabChar: takes the first character that is not a space off the text.
FString FTreeItem::GrabChar(FString *pStr)
{
    FString Char;
    if (pStr->Len()) {
        do {
            Char = pStr->Left(1);
            *pStr = pStr->Mid(1);
        } while (!appStricmp(*Char, L" "));
    } else {
        Char = L"";
    }
    return Char;
}

// FTreeItem::Val: the value of the digits a text begins with.
FLOAT FTreeItem::Val(FString Value)
{
    FLOAT Result = 0;
    for (INT i = 0; i < Value.Len(); i++) {
        FString Char = Value.Mid(i, 1);
        if (appStricmp(*Char, L"0") >= 0 && appStricmp(*Char, L"9") <= 0) {
            Result = Result * 10;
            Result = Result + appAtoi(*Char);
        } else if (appStricmp(*Char, L" ")) {
            break;
        }
    }
    return Result;
}

// FObjectsItem::GetParentObject
UObject *FObjectsItem::GetParentObject()
{
    return Objects(0);
}

// WObjectProperties::GetRoot
FTreeItem *WObjectProperties::GetRoot()
{
    return &Root;
}

// FConfigItem::SortIndex
QWORD FConfigItem::SortIndex()
{
    return (QWORD)this + ((QWORD)3 << 32);
}

// FPropertyItem::Expand: a line for each element of an array, for each member of a structure, or
// for the object the property points to.
void FPropertyItem::Expand()
{
    if (Property->ArrayDim > 1 && ArrayIndex == -1) {
        Sorted = 0;
        for (INT i = 0; i < Property->ArrayDim; i++)
            Children.AddItem(new(L"FPropertyItem") FPropertyItem(OwnerProperties, this, Property,
                Name, i * Property->ElementSize, i, 666));
    } else if (UArrayProperty *ArrayProperty = Cast<UArrayProperty>(Property)) {
        Sorted = 0;
        FArray *Array = (FArray *)GetReadAddress(this, 0);
        if (Array)
            for (INT i = 0; i < Array->ArrayNum; i++)
                Children.AddItem(new(L"FPropertyItem") FPropertyItem(OwnerProperties, this,
                    ArrayProperty->Inner, Name, i * ArrayProperty->Inner->ElementSize, i, 666));
    } else if (UStructProperty *StructProperty = Cast<UStructProperty>(Property)) {
        for (TFieldIterator<UProperty, CLASS_IsAUProperty> It(StructProperty->Struct); It; ++It)
            if (AcceptFlags(It->PropertyFlags))
                Children.AddItem(new(L"FPropertyItem") FPropertyItem(OwnerProperties, this, *It,
                    It->GetFName(), It->Offset, -1, 666));
    } else if (UObjectProperty *ObjectProperty = Cast<UObjectProperty>(Property)) {
        UObject *Object = *(UObject **)GetReadAddress(this, 0);
        if (Object) {
            FObjectsItem *Item = new(L"FObjectsItem") FObjectsItem(OwnerProperties, this,
                Object->GetFullName(), CPF_Edit, 1, EditInlineNotify);
            Item->SetObjects(&Object, 1);
            Children.AddItem(Item);
        } else {
            Children.AddItem(new(L"FNewObjectItem") FNewObjectItem(OwnerProperties, this,
                ObjectProperty));
        }
    }
    FTreeItem::Expand();
}

// Scaffolding for the link, not part of the unit.
void Driver_ItemArrays(TDelegate *Actions)
{
    Actions[0] = (TDelegate)&FPropertyItem::OnArrayAdd;
    Actions[1] = (TDelegate)&FPropertyItem::OnArrayInsert;
    Actions[2] = (TDelegate)&FPropertyItem::OnArrayDelete;
}

// Scaffolding for the link, not part of the unit.
void Driver_1f170(FPropertyItem **Items)
{
    Items[0]->FPropertyItem::~FPropertyItem();
    Items[1]->FPropertyItem::~FPropertyItem();
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);

void Driver_Eval(FTreeItem *Item, FString *Texts, FLOAT *Results)
{
    Escape(&GMalloc);
    Item->Eval(Texts[0], &Results[0]);
    Item->Eval(Texts[1], &Results[1]);
}

void Driver_PropertyExpand(FPropertyItem *Item)
{
    Escape(&GMalloc);
    Item->FPropertyItem::Expand();
}

void Driver_Text(FPropertyItem **Items)
{
    TCHAR Text[4096];
    Items[0]->GetPropertyText(Text);
    Escape(Text);
    Items[1]->GetPropertyText(Text);
    Escape(Text);
}
