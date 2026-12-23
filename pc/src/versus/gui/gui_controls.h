// gui/gui_controls.h -- the GUI package: every control that the program registers
//
// The evidence is that of versus_gui_core.h. A class declares the virtual functions whose slot in
// its retail table differs from that of its base.
// No text of the game, its scripts or its editor has these names, and a unit that uses one has to
// record it as invented:
// delegateOnDrawItem, delegateOnAdjustTop, delegateCompareItem, delegateOnDrawCaption.
#ifndef VERSUS_GUI_GUI_CONTROLS_H
#define VERSUS_GUI_GUI_CONTROLS_H

#include "gui_core.h"
#include "multi_column_sort_data.h"

class UBrowser_Keys;
class UCanvas;
class UClass;
class UGUIButton;
class UGUICadre;
class UGUIChatBox;
class UGUICheckBox;
class UGUICheckBoxButton;
class UGUICircularList;
class UGUIComboBox;
class UGUIComboButton;
class UGUIEditBox;
class UGUIGFXButton;
class UGUIHorzGripButton;
class UGUIHorzList;
class UGUIHorzScrollBar;
class UGUIHorzScrollButton;
class UGUIHorzScrollZone;
class UGUIImage;
class UGUILabel;
class UGUILabelPad;
class UGUIList;
class UGUIListBase;
class UGUIListBox;
class UGUIListBoxBase;
class UGUIListFriends;
class UGUIMenuOption;
class UGUIMOTDInfoBox;
class UGUIMultiColumnList;
class UGUIMultiColumnListBox;
class UGUIMultiColumnListHeader;
class UGUIMultiPageLabel;
class UGUIMultiPageLabelBox;
class UGUINumericEdit;
class UGUIPageWaitLaunch;
class UGUIPanel;
class UGUIProgressBar;
class UGUIScrollBarBase;
class UGUIScrollText;
class UGUIScrollTextBox;
class UGUISearchFilterBox;
class UGUISessionInfoBox;
class UGUISlider;
class UGUISpinnerButton;
class UGUISplitter;
class UGUITabButton;
class UGUITabControl;
class UGUITabPanel;
class UGUITitleBar;
class UGUIVertGripButton;
class UGUIVertList;
class UGUIVertScrollBar;
class UGUIVertScrollBarLabel;
class UGUIVertScrollButton;
class UGUIVertScrollZone;
class UMaterial;
class UmoEditBox;
class UmoImageListMap;
class UmoListEditBox;
class UmoListEditBox_GameMode;
class UmoNumericEdit;
class USMapSettings;
class UStrategicMap;
class UTexture;

// GUI.GUIImage: 0x1ac bytes
class UGUIImage : public UGUIComponent {
public:
    virtual ~UGUIImage();
    static void InternalConstructor(void *Mem);

    virtual void Draw(UCanvas *Canvas);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    UMaterial *Image;
    FColor ImageColor;
    BYTE ImageStyle;
    BYTE ImageRenderStyle;
    BYTE ImageAlign;
    INT x1;
    INT y1;
    INT x2;
    INT y2;
};

// GUI.GUILabel: 0x1c4 bytes
class UGUILabel : public UGUIComponent {
public:
    virtual ~UGUILabel();
    static void InternalConstructor(void *Mem);

    virtual void Draw(UCanvas *Canvas);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    FStringNoInit Caption;
    BYTE TextAlign;
    FColor TextColor;
    FColor FocusedTextColor;
    BYTE TextStyle;
    FStringNoInit TextFont;
    BITFIELD bTransparent : 1;
    BITFIELD bMultiLine : 1;
    FColor BackColor;
    FLOAT DecalY;
};

// GUI.GUILabelPad: 0x1c8 bytes
class UGUILabelPad : public UGUILabel {
public:
    virtual ~UGUILabelPad();
    static void InternalConstructor(void *Mem);

    virtual void Draw(UCanvas *Canvas);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    BITFIELD bCadre : 1;
    BITFIELD bFond : 1;
};

// GUI.GUIButton: 0x1b0 bytes
class UGUIButton : public UGUIComponent {
public:
    virtual ~UGUIButton();
    static void InternalConstructor(void *Mem);

    virtual void Draw(UCanvas *Canvas);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    FLOAT CaptionLeft;
    FStringNoInit Caption;
    BYTE CaptionJustification;
    BITFIELD bHorizontal : 1;
    BITFIELD bGetTextSize : 1;
    BITFIELD bCenter : 1;
    BITFIELD bRight : 1;
    FLOAT TextWidth;
    FLOAT TextHeight;
};

// GUI.GUIGFXButton: 0x1cc bytes
class UGUIGFXButton : public UGUIButton {
public:
    virtual ~UGUIGFXButton();
    static void InternalConstructor(void *Mem);

    virtual void Draw(UCanvas *Canvas);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    UMaterial *Graphic;
    BYTE Position;
    INT TexLeft;
    INT TexTop;
    INT TexWidth;
    INT TexHeight;
    BITFIELD bCheckBox : 1;
    BITFIELD bPassCode : 1;
    BITFIELD bClientBound : 1;
    BITFIELD bChecked : 1;
};

// GUI.GUISpinnerButton: 0x1d0 bytes
class UGUISpinnerButton : public UGUIGFXButton {
public:
    virtual ~UGUISpinnerButton();
    static void InternalConstructor(void *Mem);
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    BITFIELD PlusButton : 1;
};

// GUI.GUICheckBox: 0x1b4 bytes
class UGUICheckBox : public UGUIComponent {
public:
    virtual ~UGUICheckBox();
    static void InternalConstructor(void *Mem);

    virtual void PreDraw(UCanvas *Canvas);
    virtual void Draw(UCanvas *Canvas);
    virtual FLOAT ActualLeft();

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    UTexture *tGraphic;
    UTexture *tGraphicUnChecked;
    FStringNoInit Caption;
    FLOAT fGraphWidth;
    FLOAT fGraphHeigth;
    BITFIELD bValue : 1;
    BITFIELD bHorizontal : 1;
    BYTE TextAlign;
    BYTE BoxAlign;
};

// GUI.GUIEditBox: 0x208 bytes
class UGUIEditBox : public UGUIButton {
public:
    virtual ~UGUIEditBox();
    static void InternalConstructor(void *Mem);

    virtual void Draw(UCanvas *Canvas);
    virtual INT MyTextLength(UCanvas *Canvas);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    FStringNoInit TextStr;
    FStringNoInit AllowedCharSet;
    BITFIELD bMaskText : 1;
    BITFIELD bIntOnly : 1;
    BITFIELD bFloatOnly : 1;
    BITFIELD bIncludeSign : 1;
    BITFIELD bConvertSpaces : 1;
    INT MaxWidth;
    BYTE TextCase;
    INT BorderOffsets[4];
    BITFIELD bReadOnly : 1;
    INT CaretPos;
    INT FirstVis;
    INT LastSizeX;
    INT LastCaret;
    INT LastLength;
    BITFIELD bAllSelected : 1;
    BYTE LastKey;
    FLOAT DelayTime;
};

// GUI.GUINumericEdit: 0x1c4 bytes
class UGUINumericEdit : public UGUIMultiComponent {
public:
    virtual ~UGUINumericEdit();
    static void InternalConstructor(void *Mem);

    virtual void Draw(UCanvas *Canvas);
    virtual INT MyTextLength(UCanvas *Canvas);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    FStringNoInit Value;
    BYTE Justified;
    INT MinValue;
    INT MaxValue;
    INT Step;
    BITFIELD bZeroInfinit : 1;
    BITFIELD bNegInfinit : 1;
    BITFIELD bMaxInfinit : 1;
    UmoNumericEdit *MyMoNumericEdit;
};

// GUI.GUIListBase: 0x1d0 bytes
class UGUIListBase : public UGUIComponent {
public:
    virtual ~UGUIListBase();
    static void InternalConstructor(void *Mem);

    virtual void DrawItem(UCanvas *Canvas, INT Item, FLOAT X, FLOAT Y, FLOAT W, FLOAT H);

    void delegateOnDrawItem(UCanvas *Canvas, INT Item, FLOAT X, FLOAT Y, FLOAT W, FLOAT H,
        UBOOL bSelected);
    void delegateOnAdjustTop(UGUIComponent *Sender);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    BITFIELD bSorted : 1;
    FColor SelectedBKColor;
    UMaterial *SelectedImage;
    INT Top;
    INT Index;
    INT OldIndex;
    INT ItemsPerPage;
    INT ItemHeight;
    INT ItemWidth;
    INT ItemCount;
    BITFIELD bHotTrack : 1;
    BITFIELD bVisibleWhenEmpty : 1;
    BITFIELD bCanUnselect : 1;
    UGUIScrollBarBase *MyScrollBar;
    FScriptDelegate __OnDrawItem__Delegate;
    FScriptDelegate __OnAdjustTop__Delegate;
};

// GUI.GUIVertList: 0x1d0 bytes
class UGUIVertList : public UGUIListBase {
public:
    virtual ~UGUIVertList();
    static void InternalConstructor(void *Mem);

    virtual void PreDraw(UCanvas *Canvas);
    virtual void Draw(UCanvas *Canvas);
    virtual UBOOL MouseReleased();

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

struct FGUIListElem {
    FString Item;
    UObject *ExtraData;
    FString ExtraStrData;

    __declspec(noinline) ~FGUIListElem() {}     // out of line in retail
};

struct FGUIList_CompareItem_Parms {
    FGUIListElem ElemA;
    FGUIListElem ElemB;
    INT          ReturnValue;

    __declspec(noinline) ~FGUIList_CompareItem_Parms() {}   // out of line in retail
};

// GUI.GUIList: 0x1ec bytes
class UGUIList : public UGUIVertList {
public:
    virtual ~UGUIList();
    static void InternalConstructor(void *Mem);

    virtual void DrawItem(UCanvas *Canvas, INT Item, FLOAT X, FLOAT Y, FLOAT W, FLOAT H);

    INT delegateCompareItem(FGUIListElem ElemA, FGUIListElem ElemB)
    {
        FGUIList_CompareItem_Parms Parms;
        Parms.ReturnValue = 0;
        Parms.ElemA = ElemA;
        Parms.ElemB = ElemB;
        ProcessDelegate(NAME_CompareItem, &__CompareItem__Delegate, &Parms, 0);
        return Parms.ReturnValue;
    }

    void execSortList(FFrame &Stack, void *const Result);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    BYTE TextAlign;
    TArrayNoInit<FGUIListElem> Elements;
    BITFIELD bInComboBox : 1;
    FScriptDelegate __CompareItem__Delegate;
};

// GUI.GUIListFriends: 0x1f8 bytes
class UGUIListFriends : public UGUIList {
public:
    virtual ~UGUIListFriends();
    static void InternalConstructor(void *Mem);

    virtual void DrawItem(UCanvas *Canvas, INT Item, FLOAT X, FLOAT Y, FLOAT W, FLOAT H);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    UTexture *TexOnline;
    UTexture *TexInvited;
    UTexture *TexPlaying;
};

struct FGUIMultiColumnList_OnColumnSized_Parms {
    INT Column;
};

struct FGUIMultiColumnList_GetSortString_Parms {
    INT     Item;
    FString ReturnValue;
};

// GUI.GUIMultiColumnList: 0x27c bytes
class UGUIMultiColumnList : public UGUIVertList {
public:
    UGUIMultiColumnList();
    virtual ~UGUIMultiColumnList();
    static void InternalConstructor(void *Mem);

    virtual void PreDraw(UCanvas *Canvas);
    virtual void Draw(UCanvas *Canvas);

    void eventOnSortChanged()
    {
        ProcessEvent(FindFunctionChecked(NAME_OnSortChanged, 0), 0, 0);
    }

    void eventOnColumnSized(INT Column)
    {
        FGUIMultiColumnList_OnColumnSized_Parms Parms;
        Parms.Column = Column;
        ProcessEvent(FindFunctionChecked(NAME_OnColumnSized, 0), &Parms, 0);
    }

    FString eventGetSortString(INT Item)
    {
        FGUIMultiColumnList_GetSortString_Parms Parms;
        Parms.Item = Item;
        ProcessEvent(FindFunctionChecked(NAME_GetSortString, 0), &Parms, 0);
        return Parms.ReturnValue;
    }

    void execAddedItem(FFrame &Stack, void *const Result);
    void execChangeSortOrder(FFrame &Stack, void *const Result);
    void execSortList(FFrame &Stack, void *const Result);
    void execUpdatedItem(FFrame &Stack, void *const Result);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    UMaterial *ArrowUp;
    UMaterial *ArrowDown;
    FColor ArrowColor;
    BITFIELD bDrawColumn : 1;
    BITFIELD bDrawArrow : 1;
    TArrayNoInit<FMultiColumnSortData> SortData;
    TArrayNoInit<INT> InvSortData;
    FStringNoInit ColumnHeadings[8];
    TArrayNoInit<FLOAT> ColumnWidths;
    TArrayNoInit<FLOAT> InitColumnPerc;
    FLOAT CellSpacing;
    INT SortColumn;
    BITFIELD SortDescending : 1;
    BITFIELD ExpandLastColumn : 1;
    BITFIELD bInitialised : 1;
    BITFIELD NeedsSorting : 1;
};

// GUI.GUIMultiColumnListHeader: 0x19c bytes
class UGUIMultiColumnListHeader : public UGUIComponent {
public:
    virtual ~UGUIMultiColumnListHeader();
    static void InternalConstructor(void *Mem);

    virtual void PreDraw(UCanvas *Canvas);
    virtual void Draw(UCanvas *Canvas);
    virtual UBOOL MouseMove(INT XDelta, INT YDelta);
    virtual UBOOL MousePressed(UBOOL IsRepeat);
    virtual UBOOL MouseReleased();
    virtual UBOOL MouseHover();

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    UGUIMultiColumnList *MyList;
    INT SizingCol;
    INT ClickingCol;
};

// GUI.GUIScrollBarBase: 0x1a4 bytes
class UGUIScrollBarBase : public UGUIMultiComponent {
public:
    virtual ~UGUIScrollBarBase();
    static void InternalConstructor(void *Mem);
    void eventAlignThumb();

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    UGUIListBase *MyList;
};

// GUI.GUIVertScrollBar: 0x1b0 bytes
class UGUIVertScrollBar : public UGUIScrollBarBase {
public:
    virtual ~UGUIVertScrollBar();
    static void InternalConstructor(void *Mem);

    virtual void PreDraw(UCanvas *Canvas);
    virtual void Draw(UCanvas *Canvas);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    FLOAT GripTop;
    FLOAT GripHeight;
    FLOAT GrabOffset;
};

// GUI.GUIHorzScrollBar: 0x1ac bytes
class UGUIHorzScrollBar : public UGUIScrollBarBase {
public:
    virtual ~UGUIHorzScrollBar();
    static void InternalConstructor(void *Mem);

    virtual void PreDraw(UCanvas *Canvas);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    FLOAT GripLeft;
    FLOAT GripWidth;
};

// GUI.GUIListBoxBase: 0x1a8 bytes
class UGUIListBoxBase : public UGUIMultiComponent {
public:
    virtual ~UGUIListBoxBase();
    static void InternalConstructor(void *Mem);

    virtual void PreDraw(UCanvas *Canvas);
    virtual void Draw(UCanvas *Canvas);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    UGUIVertScrollBar *ScrollBar;
    BITFIELD bVisibleWhenEmpty : 1;
};

// GUI.GUIListBox: 0x1ac bytes
class UGUIListBox : public UGUIListBoxBase {
public:
    virtual ~UGUIListBox();
    static void InternalConstructor(void *Mem);
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    UGUIList *List;
};

// GUI.GUIMultiColumnListBox: 0x1b0 bytes
class UGUIMultiColumnListBox : public UGUIListBoxBase {
public:
    virtual ~UGUIMultiColumnListBox();
    static void InternalConstructor(void *Mem);

    virtual void PreDraw(UCanvas *Canvas);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    UGUIMultiColumnList *List;
    UGUIMultiColumnListHeader *Header;
};

// GUI.GUICircularList: 0x1d8 bytes
class UGUICircularList : public UGUIListBase {
public:
    virtual ~UGUICircularList();
    static void InternalConstructor(void *Mem);

    virtual void Draw(UCanvas *Canvas);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    BITFIELD bCenterInBounds : 1;
    BITFIELD bFillBounds : 1;
    BITFIELD bIgnoreBackClick : 1;
    BITFIELD bAllowSelectEmpty : 1;
    INT FixedItemsPerPage;
};

// GUI.GUIHorzList: 0x1d0 bytes
class UGUIHorzList : public UGUIListBase {
public:
    virtual ~UGUIHorzList();
    static void InternalConstructor(void *Mem);

    virtual void Draw(UCanvas *Canvas);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

// GUI.GUIPanel: 0x1a8 bytes
class UGUIPanel : public UGUIMultiComponent {
public:
    virtual ~UGUIPanel();
    static void InternalConstructor(void *Mem);

    virtual void Draw(UCanvas *Canvas);
    virtual UBOOL PerformHitTest(INT MouseX, INT MouseY);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    UMaterial *Background;
    BITFIELD bDrawBoundingBox : 1;
};

// GUI.GUITabPanel: 0x1b0 bytes
class UGUITabPanel : public UGUIPanel {
public:
    virtual ~UGUITabPanel();
    static void InternalConstructor(void *Mem);

    virtual void PreDraw(UCanvas *Canvas);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    BITFIELD bFillHeight : 1;
    UGUITabButton *MyButton;
};

// GUI.GUITabButton: 0x1b8 bytes
class UGUITabButton : public UGUIButton {
public:
    virtual ~UGUITabButton();
    static void InternalConstructor(void *Mem);

    virtual void Draw(UCanvas *Canvas);
    virtual UBOOL MousePressed(UBOOL IsRepeat);
    virtual UBOOL MouseReleased();

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    BITFIELD bForceFlash : 1;
    BITFIELD bActive : 1;
    UGUITabPanel *MyPanel;
};

// GUI.GUITabControl: 0x1d0 bytes
class UGUITabControl : public UGUIMultiComponent {
public:
    virtual ~UGUITabControl();
    static void InternalConstructor(void *Mem);

    virtual void PreDraw(UCanvas *Canvas);
    virtual void Draw(UCanvas *Canvas);
    virtual UGUIComponent *UnderCursor(FLOAT MouseX, FLOAT MouseY);
    virtual UBOOL SpecialHit();

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    BITFIELD bDockPanels : 1;
    TArrayNoInit<UGUITabButton *> TabStack;
    UGUITabButton *ActiveTab;
    FStringNoInit BackgroundStyleName;
    UGUIStyles *BackgroundStyle;
    UMaterial *BackgroundImage;
    FLOAT TabHeight;
    BITFIELD bFillSpace : 1;
};

// GUI.GUIScrollText: 0x244 bytes
class UGUIScrollText : public UGUIList {
public:
    virtual ~UGUIScrollText();
    static void InternalConstructor(void *Mem);

    virtual void PreDraw(UCanvas *Canvas);
    virtual void Draw(UCanvas *Canvas);
    virtual void DrawItem(UCanvas *Canvas, INT Item, FLOAT X, FLOAT Y, FLOAT W, FLOAT H);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    FStringNoInit Content;
    FStringNoInit Separator;
    INT VisibleLines;
    INT VisibleChars;
    INT oldWidth;
    BYTE ScrollState;
    BITFIELD bNewContent : 1;
    BITFIELD bStopped : 1;
    INT MaxHistory;
    FStringNoInit NewText;
    BITFIELD bRepeat : 1;
    BITFIELD bNoTeletype : 1;
    FLOAT InitialDelay;
    FLOAT CharDelay;
    FLOAT EOLDelay;
    FLOAT RepeatDelay;
    FScriptDelegate __OnEndOfLine__Delegate;
};

// GUI.GUIScrollTextBox: 0x1c4 bytes
class UGUIScrollTextBox : public UGUIListBoxBase {
public:
    virtual ~UGUIScrollTextBox();
    static void InternalConstructor(void *Mem);
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    UGUIScrollText *MyScrollText;
    BITFIELD bRepeat : 1;
    BITFIELD bNoTeletype : 1;
    BITFIELD bStripColors : 1;
    FLOAT InitialDelay;
    FLOAT CharDelay;
    FLOAT EOLDelay;
    FLOAT RepeatDelay;
    BYTE TextAlign;
};

// GUI.GUIMultiPageLabel: 0x1cc bytes
class UGUIMultiPageLabel : public UGUIComponent {
public:
    virtual ~UGUIMultiPageLabel();
    static void InternalConstructor(void *Mem);
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    FStringNoInit Caption;
    TArrayNoInit<FString> MsgArray;
    UTexture *MatPadUp;
    UTexture *MatPadDown;
    INT MaxLines;
    INT Decal;
    INT ItemCount;
    UGUIVertScrollBarLabel *MyScrollBar;
    BITFIELD bDrawColumn : 1;
    INT MsgWidth;
    INT NewWidth;
};

// GUI.GUIMultiPageLabelBox: 0x1ac bytes
class UGUIMultiPageLabelBox : public UGUIMultiComponent {
public:
    virtual ~UGUIMultiPageLabelBox();
    static void InternalConstructor(void *Mem);

    virtual void PreDraw(UCanvas *Canvas);
    virtual void Draw(UCanvas *Canvas);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    UGUIVertScrollBarLabel *ScrollBar;
    UGUIMultiPageLabel *MultiLabel;
    BITFIELD bDrawColumn : 1;
};

// GUI.GUIVertScrollBarLabel: 0x1b4 bytes
class UGUIVertScrollBarLabel : public UGUIScrollBarBase {
public:
    virtual ~UGUIVertScrollBarLabel();
    static void InternalConstructor(void *Mem);

    virtual void PreDraw(UCanvas *Canvas);
    virtual void Draw(UCanvas *Canvas);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    FLOAT GripTop;
    FLOAT GripHeight;
    FLOAT GrabOffset;
    UGUIMultiPageLabel *MyLabel;
};

// GUI.GUIChatBox: 0x1f0 bytes
class UGUIChatBox : public UGUIMultiComponent {
public:
    virtual ~UGUIChatBox();
    static void InternalConstructor(void *Mem);

    virtual void PreDraw(UCanvas *Canvas);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    UGUIEditBox *ChatBox;
    UGUIList *ResultBox;
    UGUIButton *TypeBox;
    FLOAT ChatHeight;
    FLOAT AntiSpam;
    FStringNoInit txtSay;
    FStringNoInit txtTeamSay;
    FStringNoInit txtTeam;
    FStringNoInit txtAntiSpam;
    FStringNoInit StToParse;
};

// GUI.GUIComboBox: 0x1c8 bytes
class UGUIComboBox : public UGUIMultiComponent {
public:
    virtual ~UGUIComboBox();
    static void InternalConstructor(void *Mem);

    virtual void PreDraw(UCanvas *Canvas);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    INT MaxVisibleItems;
    BITFIELD bListItemsOnly : 1;
    BITFIELD bShowListOnFocus : 1;
    BITFIELD bReadOnly : 1;
    INT Index;
    FStringNoInit TextStr;
    UGUIList *List;
    UGUIEditBox *Edit;
    UGUIListBox *ListBox;
    UGUIComboButton *DownButton;
};

struct FGUISlider_OnDrawCaption_Parms {
    FString ReturnValue;
};

// GUI.GUISlider: 0x1b8 bytes
class UGUISlider : public UGUIComponent {
public:
    virtual ~UGUISlider();
    static void InternalConstructor(void *Mem);

    virtual void Draw(UCanvas *Canvas);

    FString delegateOnDrawCaption()
    {
        FGUISlider_OnDrawCaption_Parms Parms;
        ProcessDelegate(NAME_OnDrawCaption, &__OnDrawCaption__Delegate, &Parms, 0);
        return Parms.ReturnValue;
    }

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    FLOAT MinValue;
    FLOAT MaxValue;
    FStringNoInit CaptionStyleName;
    FLOAT Value;
    UGUIStyles *CaptionStyle;
    BITFIELD bIntSlider : 1;
    FScriptDelegate __OnDrawCaption__Delegate;
};

// GUI.GUIMenuOption: 0x1e4 bytes
class UGUIMenuOption : public UGUIMultiComponent {
public:
    virtual ~UGUIMenuOption();
    static void InternalConstructor(void *Mem);

    virtual void PreDraw(UCanvas *Canvas);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    UGUILabel *MyLabel;
    UGUIComponent *MyComponent;
    FName ComponentClassName;
    FStringNoInit Caption;
    FStringNoInit LabelFont;
    FColor LabelColor;
    FStringNoInit LabelStyle;
    BYTE LabelJustification;
    BYTE ComponentJustification;
    FLOAT CaptionWidth;
    FLOAT ComponentWidth;
    BITFIELD bHeightFromComponent : 1;
    BITFIELD bHeightToComponent : 1;
    BITFIELD bFlipped : 1;
    BITFIELD bSquare : 1;
    BITFIELD bVerticalLayout : 1;
    BITFIELD bLabelMultiline : 1;
    BITFIELD bLabelOnBottom : 1;
};

// GUI.moEditBox: 0x1ec bytes
class UmoEditBox : public UGUIMenuOption {
public:
    virtual ~UmoEditBox();
    static void InternalConstructor(void *Mem);
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    UGUIEditBox *MyEditBox;
    BITFIELD bReadOnly : 1;
};

struct FmoListEditBox_AddItem_Parms {
    FString Item;
    FString strItem;

    __declspec(noinline) ~FmoListEditBox_AddItem_Parms() {}     // out of line in retail
};

// GUI.moListEditBox: 0x200 bytes
class UmoListEditBox : public UmoEditBox {
public:
    virtual ~UmoListEditBox();
    static void InternalConstructor(void *Mem);
    void eventAddItem(const FString &Item, const FString &strItem)
    {
        FmoListEditBox_AddItem_Parms Parms;
        Parms.Item = Item;
        Parms.strItem = strItem;
        ProcessEvent(FindFunctionChecked(NAME_AddItem, 0), &Parms, 0);
    }

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    UGUIList *MyList;
    INT Index;
    INT ItemCount;
    FScriptDelegate __OnArrowClick__Delegate;
};

// GUI.moListEditBox_GameMode: 0x200 bytes
class UmoListEditBox_GameMode : public UmoListEditBox {
public:
    virtual ~UmoListEditBox_GameMode();
    static void InternalConstructor(void *Mem);
    void execFillList(FFrame &Stack, void *const Result);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

// GUI.GUIPageWaitLaunch: 0x2f0 bytes
class UGUIPageWaitLaunch : public UGUIPage {
public:
    virtual ~UGUIPageWaitLaunch();
    static void InternalConstructor(void *Mem);
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    FStringNoInit GameStart;
    BITFIELD bValidated : 1;
    BITFIELD bGameStartOnLeft : 1;
};

// GUI.StrategicMap: 0x31c bytes
class UStrategicMap : public UGUIPageWaitLaunch {
public:
    virtual ~UStrategicMap();
    static void InternalConstructor(void *Mem);
    void execUpdateStrategicMapPosition(FFrame &Stack, void *const Result);
    void execUpdateTeamMate(FFrame &Stack, void *const Result);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    INT FloorIndex;
    INT DesiredFloorIndex;
    UGUIImage *StrategicMapImageControl;
    UGUIImage *YouAreHereDotControl;
    UGUIImage *TeamMatesImages[2];
    BITFIELD bFade : 1;
    FColor ShowSpotColor;
    FColor HideSpotColor;
    FColor ShowTeamMateColor;
    FColor HideTeamMateColor;
};

// GUI.Browser_Keys: 0x1178 bytes
class UBrowser_Keys : public UGUIMultiColumnList {
public:
    virtual ~UBrowser_Keys();
    static void InternalConstructor(void *Mem);
    void execNativeSaveAllkey(FFrame &Stack, void *const Result);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    FStringNoInit KeyLabel[45];
    FStringNoInit Alias[45];
    TArrayNoInit<BITFIELD> bSection;
    INT Key[45];
    FStringNoInit KeyName[45];
    FStringNoInit LKeyName[45];
    FStringNoInit Description[45];
    INT OldKey[45];
    FStringNoInit OldKeyName[45];
    INT KeyChanged[45];
    TArrayNoInit<BYTE> RemoveKey;
    UGUILabel *DescLabel;
    BITFIELD bSetNextKeyPress : 1;
    INT NewIndex;
    INT NewSubIndex;
    FStringNoInit SectionStyleName;
    UGUIStyles *SectionStyle;
};

// GUI.GUICadre: 0x190 bytes
class UGUICadre : public UGUIComponent {
public:
    virtual ~UGUICadre();
    static void InternalConstructor(void *Mem);

    virtual void Draw(UCanvas *Canvas);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

// GUI.GUICheckBoxButton: 0x1cc bytes
class UGUICheckBoxButton : public UGUIGFXButton {
public:
    virtual ~UGUICheckBoxButton();
    static void InternalConstructor(void *Mem);
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

// GUI.GUIHorzGripButton: 0x1cc bytes
class UGUIHorzGripButton : public UGUIGFXButton {
public:
    virtual ~UGUIHorzGripButton();
    static void InternalConstructor(void *Mem);
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

// GUI.GUIHorzScrollButton: 0x1d0 bytes
class UGUIHorzScrollButton : public UGUIGFXButton {
public:
    virtual ~UGUIHorzScrollButton();
    static void InternalConstructor(void *Mem);

    virtual void Draw(UCanvas *Canvas);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    BITFIELD LeftButton : 1;
};

// GUI.GUIHorzScrollZone: 0x198 bytes
class UGUIHorzScrollZone : public UGUIComponent {
public:
    virtual ~UGUIHorzScrollZone();
    static void InternalConstructor(void *Mem);

    virtual void Draw(UCanvas *Canvas);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    FScriptDelegate __OnScrollZoneClick__Delegate;
};

// GUI.GUIMOTDInfoBox: 0x1a0 bytes
class UGUIMOTDInfoBox : public UGUIMultiComponent {
public:
    virtual ~UGUIMOTDInfoBox();
    static void InternalConstructor(void *Mem);

    virtual void PreDraw(UCanvas *Canvas);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

// GUI.GUIProgressBar: 0x1e4 bytes
class UGUIProgressBar : public UGUIComponent {
public:
    virtual ~UGUIProgressBar();
    static void InternalConstructor(void *Mem);

    virtual void Draw(UCanvas *Canvas);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    UMaterial *BarBack;
    UMaterial *BarTop;
    FColor BarColor;
    FLOAT Low;
    FLOAT High;
    FLOAT Value;
    FLOAT CaptionWidth;
    BYTE CaptionAlign;
    BYTE ValueRightAlign;
    FStringNoInit Caption;
    FStringNoInit FontName;
    FStringNoInit ValueFontName;
    FLOAT GraphicMargin;
    FLOAT ValueRightWidth;
    BITFIELD bShowLow : 1;
    BITFIELD bShowHigh : 1;
    BITFIELD bShowValue : 1;
    INT NumDecimals;
};

// GUI.GUISearchFilterBox: 0x1a0 bytes
class UGUISearchFilterBox : public UGUIMultiComponent {
public:
    virtual ~UGUISearchFilterBox();
    static void InternalConstructor(void *Mem);

    virtual void PreDraw(UCanvas *Canvas);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

// GUI.GUISessionInfoBox: 0x1a0 bytes
class UGUISessionInfoBox : public UGUIMultiComponent {
public:
    virtual ~UGUISessionInfoBox();
    static void InternalConstructor(void *Mem);

    virtual void PreDraw(UCanvas *Canvas);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

// GUI.GUISplitter: 0x1b8 bytes
class UGUISplitter : public UGUIPanel {
public:
    virtual ~UGUISplitter();
    static void InternalConstructor(void *Mem);

    virtual void PreDraw(UCanvas *Canvas);
    virtual void Draw(UCanvas *Canvas);
    virtual UBOOL MouseMove(INT XDelta, INT YDelta);
    virtual UBOOL MousePressed(UBOOL IsRepeat);
    virtual UBOOL MouseHover();
    void SplitterUpdatePositions();

    void execSplitterUpdatePositions(FFrame &Stack, void *const Result);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    BYTE SplitOrientation;
    FLOAT SplitPosition;
    BITFIELD bFixedSplitter : 1;
    BITFIELD bDrawSplitter : 1;
    FLOAT SplitAreaSize;
};

// GUI.GUITitleBar: 0x1a8 bytes
class UGUITitleBar : public UGUIComponent {
public:
    virtual ~UGUITitleBar();
    static void InternalConstructor(void *Mem);

    virtual void PreDraw(UCanvas *Canvas);
    virtual void Draw(UCanvas *Canvas);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    FStringNoInit Caption;
    BYTE Justification;
    BITFIELD bDockTop : 1;
    BITFIELD bUseTextHeight : 1;
    UMaterial *Effect;
};

// GUI.GUIVertGripButton: 0x1cc bytes
class UGUIVertGripButton : public UGUIGFXButton {
public:
    virtual ~UGUIVertGripButton();
    static void InternalConstructor(void *Mem);
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

// GUI.GUIVertScrollButton: 0x1d0 bytes
class UGUIVertScrollButton : public UGUIGFXButton {
public:
    virtual ~UGUIVertScrollButton();
    static void InternalConstructor(void *Mem);

    virtual void Draw(UCanvas *Canvas);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    BITFIELD UpButton : 1;
};

// GUI.GUIVertScrollZone: 0x198 bytes
class UGUIVertScrollZone : public UGUIComponent {
public:
    virtual ~UGUIVertScrollZone();
    static void InternalConstructor(void *Mem);

    virtual void Draw(UCanvas *Canvas);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    FScriptDelegate __OnScrollZoneClick__Delegate;
};

// GUI.moImageListMap: 0x1f0 bytes
class UmoImageListMap : public UGUIMenuOption {
public:
    virtual ~UmoImageListMap();
    static void InternalConstructor(void *Mem);

    virtual void PreDraw(UCanvas *Canvas);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    FColor SelectedColor;
    FColor UnSelectedColor;
    USMapSettings *MapSetting;
};

#endif // VERSUS_GUI_GUI_CONTROLS_H
