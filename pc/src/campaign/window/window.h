// window.h -- the classes of the Window package
//
// The class names are the texts that the GetWindowClassName functions give. The slots and offsets are those of the
// tables 0x110b8610 (WButton), 0x110b8708 (WCoolButton), 0x110bacf8 (WComboBox), 0x110bae10 (WTrackBar), 0x110b90f8
// (WListBox), 0x110b9b90 (WItemBox) and 0x110b9c88 (WProperties). The names of the functions and members repeat
// those of the same classes in Versus, most of them invented there. The virtual functions are named after the
// messages for which WWindow::WndProc (0xe010) calls them. Slots nothing identifies keep their numbers.
#ifndef CAMPAIGN_WINDOW_WINDOW_H
#define CAMPAIGN_WINDOW_WINDOW_H

#include "../../unreal_types.h"
#include "../core/containers.h"
#include "../core/app_strings.h"
#include "../object/name.h"
#include "../core/notify_hook.h"
#include "window_api.h"
#include "geometry.h"
#include "delegate.h"

class FArchive;
class FTreeItem;
class WDragInterceptor;
class WWindow;

// The object a window forwards its key and button messages to before handling them.
class FControlSnoop {
public:
    virtual void SnoopChar(WWindow *Window, INT Char);
    virtual void SnoopKeyDown(WWindow *Window, INT Key);
    virtual void SnoopLeftMouseDown(WWindow *Window, FPoint Location);
    virtual void SnoopRightMouseDown(WWindow *Window, FPoint Location);
};

// A window: 0x38 bytes, 57 virtual functions.
class WWindow : public FCommandTarget {
public:
    WWindow(FName InPersistentName = FName(NAME_None), WWindow *InOwnerWindow = 0)
        : hWnd(0), PersistentName(InPersistentName), ControlId(0), NextControlId(0x2000),
          Destroyed(0), MdiChild(0), OwnerWindow(InOwnerWindow), NotifyHook(0), Snoop(0)
    {
    }
    virtual ~WWindow();
    virtual void Show(UBOOL bShow);
    virtual void Serialize(FArchive &Ar);
    virtual const TCHAR *GetPackageName();
    virtual void DoDestroy();
    virtual void GetWindowClassName(TCHAR *Result);
    virtual LONG WndProc(UINT Message, UINT wParam, LONG lParam);
    virtual LONG CallDefaultProc(UINT Message, UINT wParam, LONG lParam);
    virtual UBOOL InterceptControlCommand(UINT Message, UINT wParam, LONG lParam);
    virtual FString GetText();
    virtual void SetText(const TCHAR *Text);
    virtual INT GetLength();
    virtual void OnCopyData(HWND Sender, tagCOPYDATASTRUCT *Data);
    virtual void OnSetFocus(HWND Other);
    virtual void OnKillFocus(HWND Other);
    virtual void OnSize(DWORD Flags, INT Width, INT Height);
    virtual void OnWindowPosChanging(INT *X, INT *Y, INT *Width, INT *Height);
    virtual void OnMove(INT X, INT Y);
    virtual void OnCommand(INT Command);
    virtual UBOOL OnSysCommand(INT Command);
    virtual void OnActivate(UBOOL bActive);
    virtual void OnChar(TCHAR Char);
    virtual void OnKeyDown(TCHAR Key);
    virtual void OnCut();
    virtual void OnCopy();
    virtual void OnPaste();
    virtual void OnShowWindow(UBOOL bShow);
    virtual void OnUndo();
    virtual void OnVScroll(UINT wParam, LONG lParam);
    virtual void OnHScroll(UINT wParam, LONG lParam);
    virtual void OnKeyUp(UINT wParam, LONG lParam);
    virtual void OnPaint();
    virtual void OnCreate();
    virtual void DrawItem(DRAWITEMSTRUCT *Info);
    virtual void MeasureItem(MEASUREITEMSTRUCT *Info);
    virtual void OnInitDialog();
    virtual void OnEnterIdle();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void OnTimer();
    virtual void OnReleaseCapture();
    virtual void OnMdiActivate(UBOOL bActive);
    virtual void OnMouseMove(DWORD Flags, FPoint Location);
    virtual void OnLeftButtonDown();
    virtual void OnLeftButtonDoubleClick();
    virtual void OnMiddleButtonDoubleClick();
    virtual void OnRightButtonDoubleClick();
    virtual void OnRightButtonDown();
    virtual void OnLeftButtonUp();
    virtual void OnRightButtonUp();
    virtual void OnFinishSplitterDrag(WDragInterceptor *Drag, UBOOL bSuccess);
    virtual UBOOL OnSetCursor();
    virtual UBOOL OnClose();
    virtual void OnDestroy();
    virtual void DrawEdges(HDC DC, RECT *Rect, UBOOL bRaised);

    HWND hWnd;
    FName PersistentName;
    _WORD ControlId;
    _WORD NextControlId;
    BITFIELD Destroyed : 1;
    BITFIELD MdiChild : 1;
    WWindow *OwnerWindow;
    FNotifyHook *NotifyHook;
    FControlSnoop *Snoop;
    TArray<WWindow *> Controls;
    UBOOL bShown;
    UINT LastwParam;
    LONG LastlParam;

    operator HWND() const { return hWnd; }
    // Destroys the window once: marks it, then calls its destroy function.
    void MaybeDestroy()                                         // 0x7280
    {
        if (!Destroyed) {
            Destroyed = 1;
            DoDestroy();
        }
    }
    FRect GetClientRect() const
    {
        RECT R;
        ::GetClientRect(hWnd, &R);
        return FRect(R);
    }
    FPoint ScreenToClient(const FPoint &InP) const
    {
        POINT P;
        P.x = InP.X;
        P.y = InP.Y;
        ::ScreenToClient(hWnd, &P);
        return FPoint(P.x, P.y);
    }
    FPoint GetCursorPos() const
    {
        FPoint P;
        ::GetCursorPos(P);
        return ScreenToClient(P);
    }
    FPoint ClientToScreen(const FPoint &InP) const
    {
        POINT P;
        P.x = InP.X;
        P.y = InP.Y;
        ::ClientToScreen(hWnd, &P);
        return FPoint(P.x, P.y);
    }
    FRect ClientToScreen(const FRect &InR) const                // 0x163e0
    {
        return FRect(ClientToScreen(InR.Min), ClientToScreen(InR.Max));
    }
    FRect ScreenToClient(const FRect &InR);                     // 0xedf0
    FRect GetWindowRect(UBOOL bConvert = 1);                    // 0xed30
    void MoveWindow(FRect Rect, UBOOL bRepaint)
    {
        ::MoveWindow(hWnd, Rect.Min.X, Rect.Min.Y, Rect.Width(), Rect.Height(), bRepaint);
    }
    // Gives the window a new size where it stands.
    void Resize(INT Width, INT Height, UBOOL bRepaint)
    {
        FRect Rect = GetWindowRect();
        ::MoveWindow(hWnd, Rect.Min.X, Rect.Min.Y, Width, Height, bRepaint);
    }
    void VerifyPosition();                                      // 0x72b0
    void SetFont(HFONT Font) { SendMessageX(*this, WM_SETFONT, (WPARAM)Font, 0); }              // 0x10c90
    void SetRedraw(UBOOL bRedraw) { SendMessageX(*this, WM_SETREDRAW, bRedraw, 0); }            // 0x10ea0
    void PerformCreateWindowEx(DWORD ExStyle, const TCHAR *WindowName, DWORD Style, INT X, INT Y, INT Width,
        INT Height, HWND Parent, HMENU Menu, HINSTANCE Instance);   // 0xee70

    static INT ModalCount;
    static LRESULT __stdcall StaticProc(HWND Window, UINT Msg, WPARAM WParam, LPARAM LParam);    // 0x9450
    static WNDPROC RegisterWindowClass(const TCHAR *Name, UINT Style);  // 0x3c0ef0
};

// A window of a system window class: unhandled messages end in that class's own procedure.
class WControl : public WWindow {
public:
    WControl(WWindow *InOwnerWindow, INT InId, WNDPROC InSuperProc)
        : WWindow(NAME_None, InOwnerWindow), WindowDefWndProc(InSuperProc)
    {
        ControlId = InId ? InId : InOwnerWindow->NextControlId++;
        OwnerWindow->Controls.AddItem(this);
    }
    ~WControl();
    virtual LONG CallDefaultProc(UINT Message, UINT wParam, LONG lParam);
    static WNDPROC RegisterWindowClass(const TCHAR *Name, const TCHAR *BaseClass);  // 0x405b80

    WNDPROC WindowDefWndProc;
};

class WLabel : public WControl {
public:
    WLabel(WWindow *InOwner, INT InId = 0, WNDPROC InSuperProc = 0)
        : WControl(InOwner, InId, InSuperProc ? InSuperProc : SuperProc) {}
    ~WLabel();
    virtual const TCHAR *GetPackageName();
    virtual void GetWindowClassName(TCHAR *Result);
    void OpenWindow(UBOOL bVisible)
    {
        PerformCreateWindowEx(0, 0, WS_CHILD | (bVisible ? WS_VISIBLE : 0), 0, 0, 0, 0, *OwnerWindow,
            (HMENU)ControlId, hInstance);
        SendMessageX(*this, WM_SETFONT, (WPARAM)GetStockObject(DEFAULT_GUI_FONT), 0);
    }

    static WNDPROC SuperProc;
};

// One part of a splitter. Its content has the window class of the pane as a parent.
class WSplitterPane : public WWindow {
public:
    WSplitterPane(WWindow *InOwner);
    ~WSplitterPane() { MaybeDestroy(); }
    virtual const TCHAR *GetPackageName();
    virtual void GetWindowClassName(TCHAR *Result);
    virtual void OnPaint();
    void OpenWindow();
};

// The bar between two panes of the owner window: the user drags it to change their sizes.
class WSplitter : public WWindow {
public:
    WSplitter(WWindow *InOwner);
    ~WSplitter() { MaybeDestroy(); }
    virtual const TCHAR *GetPackageName();
    virtual void GetWindowClassName(TCHAR *Result);
    virtual void OnPaint();
    virtual void OnMouseMove(DWORD Flags, FPoint Location);
    virtual void OnLeftButtonDown();
    virtual void OnLeftButtonUp();
    virtual UBOOL OnSetCursor();
    void OpenWindow(UBOOL bVertical);
    void UpdatePanes();

    UBOOL Vertical;         // the bar stands between a left and a right pane
    FLOAT Percent;          // its place in the owner window
};

// Keeps windows at their distance from the edges of their parents. The class and all its names are invented.
class FWindowAnchors {
public:
    void Apply();                           // 0x407700
    INT unk_0;
};

// A window with two panes and a splitter between them.
class WSplitterContainer : public WWindow {
public:
    virtual void OnDestroy();
    void OpenWindow(UBOOL bVertical);       // 0x408250
    void ResizePanes();                     // 0x407b00
    void SetSplitterPercent(FLOAT Percent); // 0x407e30

    WSplitter *Splitter;
    WSplitterPane *FirstPane;
    WSplitterPane *SecondPane;
    FWindowAnchors *Anchors;
};

// The delegates of the controls are named after the notification that calls them.
class WButton : public WControl {
public:
    WButton(WWindow *InOwner, INT InId = 0, FDelegate InClicked = FDelegate(),
        WNDPROC InSuperProc = 0);
    ~WButton();
    virtual const TCHAR *GetPackageName();
    virtual void GetWindowClassName(TCHAR *Result);
    virtual UBOOL InterceptControlCommand(UINT Message, UINT wParam, LONG lParam);
    virtual void DrawItem(DRAWITEMSTRUCT *Info);
    virtual void NotifyClicked();
    // Shows a text, or hides the button without one.
    void ShowText(const TCHAR *Text);
    void SetBitmap(HANDLE NewBitmap);
    UBOOL IsChecked();
    void SetCheck(INT Check);
    void OpenWindow(UBOOL bVisible, INT X, INT Y, INT Width, INT Height, const TCHAR *Text, UBOOL bPicture,
        DWORD Style);                                                   // 0x40c7d0

    FDelegate ClickDelegate;
    FDelegate DoubleClickDelegate;
    FDelegate PushDelegate;
    FDelegate UnPushDelegate;
    FDelegate SetFocusDelegate;
    FDelegate KillFocusDelegate;
    HANDLE Bitmap;
    UBOOL bDown;
    UBOOL bOwnerDraw;       // the button keeps its state itself

    static WNDPROC SuperProc;
};

// A button that draws its own frame.
class WCoolButton : public WButton {
public:
    WCoolButton(WWindow *InOwner, INT InId = 0, FDelegate InClicked = FDelegate(),
        DWORD InFrameFlags = 5)
        : WButton(InOwner, InId, InClicked), unk_90(0), FrameFlags(InFrameFlags)
    {
    }
    ~WCoolButton();
    virtual const TCHAR *GetPackageName();
    virtual void GetWindowClassName(TCHAR *Result);
    virtual void OnDestroy();
    void OpenWindow(UBOOL bVisible, INT X, INT Y, INT Width, INT Height, const TCHAR *Text);    // 0x40cd40

    HANDLE unk_90;
    DWORD FrameFlags;

    static WCoolButton *Highlighted;
    static WNDPROC SuperProc;
};

// A button that opens a page of the web.
class WUrlButton : public WCoolButton {
public:
    WUrlButton(WWindow *InOwner, const TCHAR *InAddress, INT InId)
        : WCoolButton(InOwner, InId, FDelegate(this, (TDelegate)&WUrlButton::OpenPage)), Address(InAddress)
    {
        FrameFlags = 0x19;
    }
    ~WUrlButton() { MaybeDestroy(); }
    virtual const TCHAR *GetPackageName();
    virtual void GetWindowClassName(TCHAR *Result);
    void OpenPage();                                                    // 0x40aa00

    FString Address;

    static WNDPROC SuperProc;                                       // 0x11317014
};

// A label that draws its text itself.
class WCustomLabel : public WLabel {
public:
    virtual void OnPaint();                                             // 0x40b550

    static WNDPROC SuperProc;                                       // 0x11316dfc
};

// A button that shows a part of a bitmap.
class WBitmapButton : public WButton {
public:
    virtual void DrawItem(DRAWITEMSTRUCT *Info);
    void Toggle();
    void OpenWindow(UBOOL bVisible, INT Kind, DWORD Style, HBITMAP InPicture, FRect InNormalPart, FRect InDownPart,
        FRect InDisabledPart);                                          // 0x40c890

    HBITMAP Picture;
    FRect NormalPart;
    FRect DownPart;
    FRect DisabledPart;
    UBOOL bToggles;         // each click changes the state

    static WNDPROC SuperProc;                                       // 0x11317030
};

// A button filled with one colour.
class WColorButton : public WButton {
public:
    virtual void DrawItem(DRAWITEMSTRUCT *Info);
    void SetColor(INT InR, INT InG, INT InB);
    void GetColor(INT &OutR, INT &OutG, INT &OutB);
    void OpenWindow(UBOOL bVisible, DWORD Style);                       // 0x40c970

    INT R, G, B;

    static WNDPROC SuperProc;                                       // 0x11316df0
};

// A frame with a title around other controls.
class WGroupBox : public WControl {
public:
    void OpenWindow(UBOOL bVisible, DWORD Style);                       // 0x40c120

    static WNDPROC SuperProc;                                       // 0x11316a28
};

// The small text that appears while the mouse rests on a window.
class WToolTip : public WControl {
public:
    WToolTip(WWindow *InOwner, INT InId = 0, WNDPROC InSuperProc = 0)
        : WControl(InOwner, InId, InSuperProc ? InSuperProc : SuperProc) {}
    ~WToolTip() { MaybeDestroy(); }
    virtual const TCHAR *GetPackageName();
    virtual void GetWindowClassName(TCHAR *Result);
    void OpenWindow();                                                  // 0x40c9b0
    void AddTool(HWND Window, FString Text, INT Id, FRect *Area = 0);   // 0x40b710

    static WNDPROC SuperProc;
};

// A window with a picture for each of its two states and a tool tip.
class WPictureButton : public WWindow {
public:
    virtual void OnSize(DWORD Flags, INT Width, INT Height);            // 0x40b870
    virtual void OnPaint();                                             // 0x408e20
    void NotifyClicked();
    void SetUp(FString InText, INT InCommand, INT X, INT Y, INT Width, INT Height, HBITMAP InNormalPicture,
        INT NormalX, INT NormalY, INT NormalWidth, INT NormalHeight, HBITMAP InDownPicture, INT DownX, INT DownY,
        INT DownWidth, INT DownHeight);                                 // 0x40b8d0
    void OpenWindow();                                                  // 0x40ca10

    HBITMAP DownPicture;
    HBITMAP NormalPicture;
    // The width and the height stand in Max.
    FRect Place;
    FRect NormalPart;
    FRect DownPart;
    FString Text;
    INT Command;
    WToolTip *ToolTip;
    UBOOL bDown;
    UBOOL bSetUp;
};

// A button with two states.
class WCheckBox : public WButton {
public:
    void NotifyParent();
    virtual void NotifyClicked();
    void OpenWindow(UBOOL bVisible, INT X, INT Y, INT Width, INT Height, const TCHAR *Text, UBOOL bInToggles,
        UBOOL bToolWindow, DWORD Style);                                // 0x40cb40

    UBOOL bToggles;

    static WNDPROC SuperProc;                                       // 0x1131702c
};

class WScrollBar : public WControl {
public:
    void OpenWindow(UBOOL bVisible, INT X, INT Y, INT Width, INT Height, UBOOL bVertical);  // 0x40cc10

    static WNDPROC SuperProc;                                       // 0x11316e04
};

class WEdit : public WControl {
public:
    WEdit(WWindow *InOwner, INT InId = 0, WNDPROC InSuperProc = 0)
        : WControl(InOwner, InId, InSuperProc ? InSuperProc : SuperProc) {}
    ~WEdit();
    virtual const TCHAR *GetPackageName();
    virtual void GetWindowClassName(TCHAR *Result);
    virtual UBOOL InterceptControlCommand(UINT Message, UINT wParam, LONG lParam);
    virtual FString GetText();
    // A text such as "=2*(3+4)" stands for its value. The names are invented.
    virtual UBOOL Evaluate(FString Expression, FLOAT *Result);
    virtual UBOOL EvaluatePart(FString *Source, FLOAT *Result, INT Priority);
    FString TakeCharacter(FString *Source);                             // 0x10540
    FLOAT ToNumber(FString Text);                                       // 0x10740
    void OpenWindow(UBOOL bVisible, UBOOL bMultiline, UBOOL bReadOnly, UBOOL bScroll, UBOOL bKeepSelection);
    UBOOL GetReadOnly();
    void SetReadOnly(UBOOL bReadOnly);
    INT GetLineCount();
    INT GetLineIndex(INT Line);
    void GetSelection(INT &First, INT &Last);
    void SetSelection(INT First, INT Last);
    UBOOL GetModify();
    void SetModify(UBOOL bModified);
    void ReplaceSelection(const TCHAR *Text);
    void ScrollCaret();

    FDelegate ChangeDelegate;

    static WNDPROC SuperProc;
};

// An edit box for formatted texts.
class WRichEdit : public WControl {
public:
    virtual UBOOL InterceptControlCommand(UINT Message, UINT wParam, LONG lParam);
    void OpenWindow(UBOOL bVisible, UBOOL bReadOnly);
    void SetLimit(INT Limit);
    void SetReadOnly(UBOOL bReadOnly);
    // The text of the window with its formats, as rich text or as plain text.
    void Load(ANSICHAR *Text, INT Size);
    void Save(ANSICHAR *Text, INT Size);

    FDelegate ChangeDelegate;

    static WNDPROC SuperProc;                                       // 0x11316a20
};

class WTrackBar : public WControl {
public:
    WTrackBar(WWindow *InOwner, INT InId = 0, WNDPROC InSuperProc = 0)
        : WControl(InOwner, InId, InSuperProc ? InSuperProc : SuperProc), ManualTicks(0) {}
    ~WTrackBar();
    virtual const TCHAR *GetPackageName();
    virtual void GetWindowClassName(TCHAR *Result);
    virtual UBOOL InterceptControlCommand(UINT Message, UINT wParam, LONG lParam);
    void OpenWindow(UBOOL bVisible, UBOOL bEdge);
    void SetTicFreq(INT Frequency);
    void SetRange(INT Low, INT High);
    INT GetPos();
    void SetPos(INT Pos);

    UBOOL ManualTicks;
    FDelegate ThumbTrackDelegate;
    FDelegate ThumbPositionDelegate;

    static WNDPROC SuperProc;
};

class WComboBox : public WControl {
public:
    WComboBox(WWindow *InOwner, INT InId = 0, WNDPROC InSuperProc = 0);
    ~WComboBox();
    virtual const TCHAR *GetPackageName();
    virtual void GetWindowClassName(TCHAR *Result);
    virtual LONG WndProc(UINT Message, UINT wParam, LONG lParam);
    virtual UBOOL InterceptControlCommand(UINT Message, UINT wParam, LONG lParam);
    virtual void AddString(const TCHAR *Text);
    virtual FString GetString(INT Index);
    virtual INT GetCount();
    virtual void SelectText(const TCHAR *Text);
    virtual void SetCurrent(INT Index);
    virtual INT GetCurrent();
    virtual INT FindString(const TCHAR *Text);
    virtual INT FindStringExact(const TCHAR *Text);
    void Empty();
    void OpenWindow(UBOOL bVisible, UBOOL bSort, DWORD Style);          // 0x40ce00

    FDelegate DoubleClickDelegate;
    FDelegate DropDownDelegate;
    FDelegate CloseComboDelegate;
    FDelegate EditChangeDelegate;
    FDelegate EditUpdateDelegate;
    FDelegate SetFocusDelegate;
    FDelegate KillFocusDelegate;
    FDelegate SelectionChangeDelegate;
    FDelegate SelectionEndOkDelegate;
    FDelegate SelectionEndCancelDelegate;

    static WNDPROC SuperProc;
};

class WListBox : public WControl {
public:
    WListBox(WWindow *InOwner, INT InId = 0, WNDPROC InSuperProc = 0)                   // 0x12b00
        : WControl(InOwner, InId, InSuperProc ? InSuperProc : SuperProc), bMultiSelect(0)
    {
    }
    ~WListBox();
    virtual const TCHAR *GetPackageName();
    virtual void GetWindowClassName(TCHAR *Result);
    virtual UBOOL InterceptControlCommand(UINT Message, UINT wParam, LONG lParam);
    virtual void OnRightButtonDown();
    DWORD GetItemData(INT Index);
    void SetItemData(INT Index, DWORD Data);
    void SetItemData(INT Index, void *Data);
    INT GetCurrent();
    void ClearSelection();
    INT SetCurrent(INT Index, UBOOL bScrollIntoView);
    void SetCaret(INT Index, UBOOL bScrollIntoView);
    INT GetTop();
    void SetTop(INT Index);
    void DeleteString(INT Index);
    INT GetCount();
    INT GetItemHeight(INT Index);
    void SetRedraw(UBOOL bRedraw) { SendMessageX(*this, WM_SETREDRAW, bRedraw, 0); }
    FRect GetItemRect(INT Index);
    void Empty();
    UBOOL GetSelected(INT Index);
    INT GetSelectedItems(INT Count, INT *Items);
    INT GetSelectedCount();
    void OpenWindow(UBOOL bVisible, UBOOL bIntegralHeight, UBOOL bInMultiSelect, UBOOL bOwnerDraw, UBOOL bSort,
        DWORD Style);                                                   // 0x40d0b0
    // The entries are texts.
    FString GetString(INT Index);                                       // 0x40ba80
    INT AddString(const TCHAR *Text);
    void InsertString(INT Index, const TCHAR *Text);
    INT FindStringExact(const TCHAR *Text);
    INT FindString(const TCHAR *Text);
    INT FindStringAgain(const TCHAR *Text);
    void InsertStringAfter(const TCHAR *Previous, const TCHAR *Text);
    // The entries are objects of the owner.
    INT AddItem(const void *Item);
    void InsertItem(INT Index, const void *Item);
    INT FindItem(const void *Item);
    INT FindItemExact(const void *Item);
    void InsertItemAfter(const void *Previous, const void *Item);
    // The entry under a point, or -1.
    INT ItemFromPoint(FPoint Point);

    FDelegate DoubleClickDelegate;
    FDelegate SelectionChangeDelegate;
    FDelegate SelectionCancelDelegate;
    FDelegate SetFocusDelegate;
    FDelegate KillFocusDelegate;
    FDelegate RightClickDelegate;
    UBOOL bMultiSelect;

    static WNDPROC SuperProc;
};

// A list of tree items: each item's data is the item itself.
class WItemBox : public WListBox {
public:
    WItemBox(WWindow *InOwner, INT InId = 0) : WListBox(InOwner, InId) {}
    ~WItemBox() { MaybeDestroy(); }
    virtual const TCHAR *GetPackageName();
    virtual void GetWindowClassName(TCHAR *Result);
    virtual void DrawItem(DRAWITEMSTRUCT *Info);                        // 0x40a6c0
    virtual void MeasureItem(MEASUREITEMSTRUCT *Info);                  // 0x40a6f0
};

// A list whose entries have a check box in front of them.
class WCheckListBox : public WListBox {
public:
    virtual void DrawItem(DRAWITEMSTRUCT *Info);                        // 0x40bb70
    virtual void OnLeftButtonDown();
    virtual void OnDestroy();                                           // 0x40d240
    void OpenWindow(UBOOL bVisible, UBOOL bIntegralHeight, UBOOL bInMultiSelect, UBOOL bSort, DWORD Style);

    HBITMAP ClearPicture;
    HBITMAP CheckedPicture;

    static WNDPROC SuperProc;                                       // 0x1131703c
};

// Follows the mouse while a splitter or a column edge is dragged.
class WDragInterceptor : public WWindow {
public:
    WDragInterceptor(WWindow *InOwner, FPoint InUnk44, FRect InDragClamp, FPoint InDrawWidth);
    ~WDragInterceptor();
    virtual const TCHAR *GetPackageName();
    virtual void GetWindowClassName(TCHAR *Result);
    virtual void OnKeyDown(TCHAR Key);
    virtual void OnReleaseCapture();
    virtual void OnMouseMove(DWORD Flags, FPoint Location);
    virtual void OnLeftButtonUp();
    virtual void OpenWindow();
    virtual void ToggleDraw(HDC InDC);          // draws the lines or takes them away, name invented

    FPoint OldMouseLocation;
    FPoint unk_44;
    FPoint DragPos;
    FPoint DragStart;
    FPoint DrawWidth;
    FRect DragClamp;
    UBOOL Success;
};

// A row of tabs. Each has a text and one value of its owner.
class WTabControl : public WControl {
public:
    WTabControl(WWindow *InOwner, INT InId = 0, WNDPROC InSuperProc = 0)
        : WControl(InOwner, InId, InSuperProc ? InSuperProc : SuperProc) {}
    void OpenWindow(UBOOL bVisible, DWORD Style);   // 0x40c010
    ~WTabControl() { MaybeDestroy(); }
    virtual const TCHAR *GetPackageName();
    virtual void GetWindowClassName(TCHAR *Result);
    virtual UBOOL InterceptControlCommand(UINT Message, UINT wParam, LONG lParam);
    void Empty();
    INT GetCount();
    INT SetCurrent(INT Index);
    INT GetCurrent();
    INT FindTab(DWORD Data);
    DWORD GetTabData(INT Index);
    void AddTab(FString Text, DWORD Data);          // 0x40b2c0
    FString GetTabText(INT Index);                  // 0x40b3c0

    FDelegate SelectionChangeDelegate;

    static WNDPROC SuperProc;
};

// One control of a dialog in the resources of the program. The name is invented.
struct FDialogControl {
    FDialogControl(INT InId, FRect InPlace, FString InText, DWORD InStyle, DWORD InExStyle);    // 0x40b220
    INT Id;
    FRect Place;
    FString Text;
    DWORD Style;
    DWORD ExStyle;
};

// A page of a property sheet. A dialog in the resources says where its controls stand.
class WPropertyPage : public WWindow {
public:
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();       // the sheet calls it for every page whenever another one comes up
    FString GetTitle();                                                 // 0x40b470
    void OpenWindow(INT DialogId, HMODULE Module);                      // 0x40c1a0
    void DestroyLabels();                                               // 0x40a8a0
    void ShowLabels();                                                  // 0x40c490
    void PlaceControl(WWindow *Control);                                // 0x40d390

    TArray<FDialogControl> DialogControls;  // the controls nothing was made for yet
    TArray<WLabel *> Labels;
    FString Title;
    INT DialogId;
};

// Shows one of several pages, chosen by a row of tabs.
class WPropertySheet : public WControl {
public:
    virtual void OnSize(DWORD Flags, INT Width, INT Height);            // 0x40ae80
    virtual void OnCreate();                                            // 0x40c6e0
    void OpenWindow(UBOOL bVisible, UBOOL bInFitPages, DWORD Style);    // 0x40c640
    void Empty();
    void ShowCurrent();                                                 // 0x40a8e0
    INT SetCurrent(INT Index);                                          // 0x40b490
    INT SetCurrent(WPropertyPage *Page);                                // 0x40b4f0
    void AddPage(WPropertyPage *Page);                                  // 0x40c790

    WTabControl *Tabs;
    TArray<WPropertyPage *> Pages;
    FWindowAnchors *Anchors;
    UBOOL bFitPages;        // the pages take the size of this window
    UBOOL bTabEdge;

    static WNDPROC SuperProc;                                       // 0x11316de4
};

// A tree of entries, as Windows draws it.
class WTreeView : public WControl {
public:
    virtual UBOOL InterceptControlCommand(UINT Message, UINT wParam, LONG lParam);
    void Empty();
    INT AddItem(const TCHAR *Text, INT Parent, UBOOL bHasChildren);
    void NotifyOwner();
    void OpenWindow(UBOOL bVisible, INT X, INT Y, INT Width, INT Height, DWORD Style);  // 0x40ccb0

    FDelegate ExpandDelegate;
    FDelegate SelectionChangeDelegate;
    FDelegate DoubleClickDelegate;

    static WNDPROC SuperProc;                                       // 0x11316ff4
};

// A list with columns.
class WListView : public WControl {
public:
    virtual UBOOL InterceptControlCommand(UINT Message, UINT wParam, LONG lParam);
    void Empty();
    void FindCurrent();
    void OpenWindow(UBOOL bVisible, DWORD Style);   // 0x40d270

    FDelegate DoubleClickDelegate;
    FDelegate SelectionChangeDelegate;

    static WNDPROC SuperProc;                                       // 0x11317034
};

class WProgressBar : public WControl {
public:
    void SetProgress(__int64 Current, __int64 Total);
    void OpenWindow(UBOOL bVisible);                // 0x40d040

    INT Percent;

    static WNDPROC SuperProc;                                       // 0x11316de8
};

// A window that lists tree items.
class WPropertiesBase : public WWindow, public FControlSnoop {
public:
    WPropertiesBase(FName InPersistentName, WWindow *InOwnerWindow)                    // 0x15b70
        : WWindow(InPersistentName, InOwnerWindow), ShowTreeLines(1), List(this), FocusItem(0)
    {
        List.Snoop = this;
    }
    virtual FTreeItem *GetRoot() = 0;
    virtual INT GetDividerWidth() = 0;
    virtual void ResizeList() = 0;
    virtual void SetItemFocus(UBOOL bFocus) = 0;
    virtual void ForceRefresh() = 0;
    virtual void BeginSplitterDrag() = 0;
    virtual FTreeItem *GetListItem(INT Index) { return (FTreeItem *)List.GetItemData(Index); }

    UBOOL ShowTreeLines;
    WItemBox List;
    FTreeItem *FocusItem;
};

// Its 64-bit members lie on four-byte boundaries.
#pragma pack(push, 4)
// A property window: two columns with a movable split, kept in a list of all such windows.
class WProperties : public WPropertiesBase {
public:
    WProperties(FName InPersistentName, WWindow *InOwnerWindow);
    ~WProperties();
    virtual void Serialize(FArchive &Ar);
    virtual void DoDestroy();
    virtual const TCHAR *GetPackageName();
    virtual void GetWindowClassName(TCHAR *Result);
    virtual void OnSize(DWORD Flags, INT Width, INT Height);
    virtual void OnActivate(UBOOL bActive);
    virtual void OnPaint();
    virtual void OnFinishSplitterDrag(WDragInterceptor *Drag, UBOOL bSuccess);
    virtual UBOOL OnSetCursor();
    virtual void OnDestroy();
    virtual void SnoopChar(WWindow *Window, INT Char);
    virtual void SnoopKeyDown(WWindow *Window, INT Key);
    virtual void SnoopLeftMouseDown(WWindow *Window, FPoint Location);
    virtual void SnoopRightMouseDown(WWindow *Window, FPoint Location);
    virtual INT GetDividerWidth();
    virtual void ResizeList();
    virtual void SetItemFocus(UBOOL bFocus);
    virtual void ForceRefresh();
    virtual void BeginSplitterDrag();
    virtual void SetValue(const TCHAR *Value);
    void OpenWindow(HWND ParentWindow = 0);
    void OnSelectionChange();
    void OnDoubleClick();

    TArray<unsigned __int64> Remembered;
    unsigned __int64 RememberedTop;
    unsigned __int64 RememberedCurrent;
    WDragInterceptor *DragInterceptor;
    INT DividerWidth;
    UBOOL bAllowRefresh;            // name invented
};
#pragma pack(pop)

#endif // CAMPAIGN_WINDOW_TYPES_H
