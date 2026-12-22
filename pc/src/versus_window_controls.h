// versus_window_controls.h -- the Window package's window, dialog and control classes
//
// Layouts as the Versus constructors show them. Class names follow what each window is used for;
// members nothing identifies keep their offsets.
//
// The units recorded from each source are tied to the exact declarations it was linked with, so
// what only the property windows, the wizard pages or the error handler use is under
// WINDOW_PROPERTIES, WINDOW_WIZARD or WINDOW_ERROR_HANDLER, which their sources define.
#ifndef VERSUS_WINDOW_CONTROLS_H
#define VERSUS_WINDOW_CONTROLS_H

typedef unsigned short TCHAR;
typedef int INT;
typedef unsigned long DWORD;
typedef unsigned short WORD;
typedef DWORD UBOOL;
typedef DWORD BITFIELD;
typedef struct HWND__ *HWND;
typedef unsigned int UINT, WPARAM;
typedef long LONG, LPARAM, LRESULT;
typedef LRESULT (__stdcall *WNDPROC)(HWND, UINT, WPARAM, LPARAM);

#if defined(WINDOW_PROPERTIES) || defined(WINDOW_WIZARD)
class FMalloc
{
public:
    virtual void *Malloc(DWORD Count, const TCHAR *Tag);
    virtual void *Realloc(void *Original, DWORD Count, const TCHAR *Tag);
    virtual void Free(void *Original);
};
extern FMalloc *GMalloc;

#endif
class FArray
{
public:
    void *Data;
    INT ArrayNum;
    INT ArrayMax;
    FArray() : Data(0), ArrayNum(0), ArrayMax(0) {}
#ifdef WINDOW_PROPERTIES
    ~FArray()
    {
        if (Data)
            GMalloc->Free(Data);
        Data = 0;
        ArrayNum = ArrayMax = 0;
    }
#endif
    void Remove(INT Index, INT Count, INT ElementSize);
    INT Add(INT Count, INT ElementSize);
};

template <class T> class TArray : public FArray
{
public:
    TArray() {}
    __declspec(noinline) ~TArray() { Remove(0, ArrayNum, sizeof(T)); }
    T &operator()(INT i) { return ((T *)Data)[i]; }
#if defined(WINDOW_PROPERTIES) || defined(WINDOW_WIZARD)
    void Empty()
    {
        ArrayNum = 0;
        if (Data) {
            GMalloc->Free(Data);
            Data = 0;
            ArrayMax = 0;
        }
    }
#endif
    INT AddItem(const T &Item)
    {
        INT Index = Add(1, sizeof(T));
        (*this)(Index) = Item;
        return Index;
    }
};

#ifdef WINDOW_WIZARD
enum EFindName { FNAME_Find, FNAME_Add };

#endif
struct FName
{
    INT Index;
    FName(INT N) : Index(N) {}
#ifdef WINDOW_WIZARD
    FName(const TCHAR *Name, EFindName FindType = FNAME_Add);
#endif
};

class FCommandTarget
{
public:
    virtual void Unused();
};
typedef void (FCommandTarget::*TDelegate)();

class FDelegate
{
public:
    FCommandTarget *TargetObject;
    TDelegate TargetInvoke;
    FDelegate() : TargetObject(0), TargetInvoke(0) {}
    FDelegate(FCommandTarget *InTargetObject, TDelegate InTargetInvoke)
        : TargetObject(InTargetObject), TargetInvoke(InTargetInvoke) {}
    virtual void operator()() { if (TargetObject) (TargetObject->*TargetInvoke)(); }
};

class WControl;
class WWindow : public FCommandTarget
{
public:
    HWND hWnd;
    FName PersistentName;
    WORD ControlId, TopControlId;
    BITFIELD Destroyed : 1;
    BITFIELD MdiChild : 1;
    WWindow *OwnerWindow;
    void *NotifyHook;
    void *Snoop;
    TArray<WControl *> Controls;
    INT unk_2c[3];
    INT unk_38;

    WWindow(FName InPersistentName = FName(0), WWindow *InOwnerWindow = 0)
        : hWnd(0), PersistentName(InPersistentName), ControlId(0), TopControlId(0x2000),
          Destroyed(0), MdiChild(0), OwnerWindow(InOwnerWindow), NotifyHook(0), Snoop(0),
          unk_38(0)
    {}
    virtual ~WWindow();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void DoDestroy();
#ifdef WINDOW_WIZARD
    operator HWND() const { return hWnd; }
#endif
    void MaybeDestroy()
    {
        if (!Destroyed) {
            Destroyed = 1;
            DoDestroy();
        }
    }
};

class WDialog : public WWindow
{
public:
    WDialog(FName InPersistentName, INT InDialogId, WWindow *InOwnerWindow = 0)
        : WWindow(InPersistentName, InOwnerWindow)
    {
        ControlId = InDialogId;
    }
#ifdef WINDOW_WIZARD
    void OnInitDialog();
#endif
#ifdef WINDOW_ERROR_HANDLER
    virtual INT VirtualSlot58(struct HINSTANCE__ *Instance);
#endif
};

#ifdef WINDOW_WIZARD
// One page of a wizard dialog.
class WWizardPage : public WDialog
{
public:
    WWindow *Owner;
    WWizardPage(const TCHAR *InText, INT InControlId, WWindow *InOwner);
};
#endif

class WControl : public WWindow
{
public:
    WNDPROC WindowDefWndProc;
    WControl(WWindow *InOwnerWindow, INT InId, WNDPROC InSuperProc);
};

class WButton : public WControl
{
public:
    FDelegate ClickDelegate;
    FDelegate DoubleClickDelegate;
    FDelegate PushDelegate;
    FDelegate UnPushDelegate;
    FDelegate SetFocusDelegate;
    FDelegate KillFocusDelegate;
    void *Unknown88;
    INT Unknown8c;
    INT Unknown90;
    static WNDPROC SuperProc;
    WButton(WWindow *InOwner, INT InId = 0, FDelegate InClicked = FDelegate(), WNDPROC InSuperProc = 0);
    ~WButton();
};

class WCheckBox : public WButton
{
public:
    UBOOL bChecked;
    INT Style;
    WCheckBox(WWindow *InOwner, INT InId = 0, FDelegate InClicked = FDelegate())
        : WButton(InOwner, InId, InClicked), bChecked(0), Style(5) {}
    ~WCheckBox();
};

class WListBox : public WControl
{
public:
    FDelegate DoubleClickDelegate;
    FDelegate SelectionChangeDelegate;
    FDelegate SelectionCancelDelegate;
    FDelegate SetFocusDelegate;
    FDelegate KillFocusDelegate;
    FDelegate RightClickDelegate;
    INT unk_88;
    static WNDPROC SuperProc;
    WListBox(WWindow *InOwner, INT InId = 0) : WControl(InOwner, InId, SuperProc), unk_88(0) {}
    ~WListBox();
};

class WItemBox : public WListBox
{
public:
    WItemBox(WWindow *InOwner, INT InId = 0);
    ~WItemBox();
};

class WEdit : public WControl
{
public:
    FDelegate ChangeDelegate;
    FDelegate SelectionChangeDelegate;
    static WNDPROC SuperProc;
    WEdit(WWindow *InOwner, INT InId = 0, WNDPROC InSuperProc = 0)
        : WControl(InOwner, InId, InSuperProc ? InSuperProc : SuperProc) {}
    ~WEdit();
};

class WLabel : public WControl
{
public:
    static WNDPROC SuperProc;
    WLabel(WWindow *InOwner, INT InId = 0) : WControl(InOwner, InId, SuperProc) {}
    ~WLabel();
};

class WTerminal;

// The edit control a terminal types into.
class WEditTerminal : public WEdit
{
public:
    WTerminal *OwnerTerminal;
    WEditTerminal(WTerminal *InOwner, INT InId = 0);
    ~WEditTerminal();
};

class FOutputDevice
{
public:
    virtual void Serialize(const TCHAR *Text, INT Event);
};

class WTerminalBase : public WWindow
{
public:
    WTerminalBase(FName InPersistentName, WWindow *InOwnerWindow)
        : WWindow(InPersistentName, InOwnerWindow) {}
    ~WTerminalBase();
};

// A scrolling text window that is also an output device.
class WTerminal : public WTerminalBase, public FOutputDevice
{
public:
    WEditTerminal Display;
    INT Chars;
    INT MaxLines;
    INT SlackLines;
    TCHAR Typing[256];
    UBOOL Shown;
    WTerminal(FName InPersistentName, WWindow *InOwnerWindow);
    ~WTerminal();
};

class FString
{
public:
    TCHAR *Data;
    INT ArrayNum;
    INT ArrayMax;
    FString() : Data(0), ArrayNum(0), ArrayMax(0) {}
    FString(const TCHAR *In);
    ~FString();
#if defined(WINDOW_PROPERTIES) || defined(WINDOW_WIZARD)
    FString(const FString &Other);
#endif
    FString &operator=(const TCHAR *Other);
#if defined(WINDOW_PROPERTIES) || defined(WINDOW_WIZARD)
    FString operator+(const TCHAR *Str) const;
    const TCHAR *operator*() const { return ArrayNum ? Data : L""; }
#endif
};

// The log window: a terminal with an icon in the notification area.
class WLog : public WTerminal
{
public:
    UINT NidMessage;
    const TCHAR *&LogFilename;
    FString LogName;
    WLog(const TCHAR *InLogName, const TCHAR *&InLogFilename, FName InPersistentName,
        WWindow *InOwnerWindow = 0);
    ~WLog();
};

// The dialog that reports a critical error: the text, three buttons and the two strings to show.
class WCrashBoxDialog : public WDialog
{
public:
    WEdit Display;
    WCheckBox CopyButton;
    WCheckBox OkButton;
    WCheckBox CancelButton;
    FString Caption;
    FString Message;
    WCrashBoxDialog(const TCHAR *InCaption, const TCHAR *InMessage);
    ~WCrashBoxDialog();
    void OnCopy();
    void EndDialogTrue();
    void EndDialogFalse();
};

inline WEditTerminal::WEditTerminal(WTerminal *InOwner, INT InId)
    : WEdit(InOwner, InId), OwnerTerminal(InOwner) {}

#endif // VERSUS_WINDOW_CONTROLS_H
