// w4_item_0136.cpp -- UGUIMultiComponent input, hit-test, and invalidation methods (Versus)

typedef unsigned char BYTE;
typedef unsigned short _WORD;
typedef int INT;
typedef unsigned long DWORD;
typedef float FLOAT;
typedef DWORD UBOOL;
typedef DWORD BITFIELD;
typedef unsigned short TCHAR;

struct FGuid;
struct FStateFrame;
class UClass;
class UFunction;

enum EName {
    NAME_None = 0,
    NAME_GUI_Delegate_ce84 = 0xce84
};

struct FName {
    INT Index;

    FName() {}
    FName(EName N) : Index(N) {}
};

class UObject;

struct FScriptDelegate {
    UObject *Object;
    FName    FunctionName;
};

class FArray {
public:
    void *Data;
    INT   ArrayNum;
    INT   ArrayMax;

    FArray() : Data(0), ArrayNum(0), ArrayMax(0) {}
    INT Num() const { return ArrayNum; }
};

template<class T> class TArray : public FArray {
public:
    ~TArray();
    T &operator()(INT i) { return ((T *)Data)[i]; }
};

class FString : public TArray<TCHAR> {
public:
    FString() {}
    FString(const FString &Other);
    ~FString();
    FString &operator=(const FString &Other);
};

class FUnknown {
public:
    virtual DWORD __stdcall QueryInterface(const FGuid &RefIID, void **InterfacePtr);
    virtual DWORD __stdcall AddRef();
    virtual DWORD __stdcall Release();
};

class UObject : public FUnknown {
public:
    virtual ~UObject();
    virtual void ProcessEvent(UFunction *Function, void *Parms, void *Result = 0);
    virtual void ProcessDelegate(FName DelegateName, FScriptDelegate *Delegate,
                                 void *Parms, void *Result = 0);
    virtual void ProcessState();
    virtual void ProcessRemoteFunction();
    virtual void PostLoad();
    virtual void Destroy();
    virtual void Serialize();
    virtual void VirtualSlot11();
    virtual void GotoState();
    virtual void GotoLabel();
    virtual void InitExecution();
    virtual void ShutdownAfterError();
    virtual void PostEditChange();
    virtual void VirtualSlot17();
    virtual void ScriptConsoleExec();
    virtual void Register();
    virtual void LanguageChange();
    virtual void VirtualSlot21();

    INT          Index;
    BYTE         unk_8[0x4];
    FStateFrame *StateFrame;
    BYTE         unk_10[0xc];
    DWORD        ObjectFlags;
    BYTE         Name[0x4];
    UClass      *Class;
};

class UGUI : public UObject {
public:
    virtual ~UGUI();

    BYTE Controller[0x4];
};

enum EMenuState {
    MSAT_Blurry   = 0,
    MSAT_Watched  = 1,
    MSAT_Focused  = 2,
    MSAT_Pressed  = 3,
    MSAT_Disabled = 4
};

class UGUIComponent : public UGUI {
public:
    virtual ~UGUIComponent();
    virtual void PreDraw();
    virtual void Draw();
    virtual UBOOL PerformHitTest(INT MouseX, INT MouseY);
    virtual void UpdateBounds();
    virtual void ActualWidth();
    virtual void ActualHeight();
    virtual void ActualLeft();
    virtual void ActualTop();
    virtual void SaveCanvasState();
    virtual void RestoreCanvasState();
    virtual UGUIComponent *UnderCursor(FLOAT MouseX, FLOAT MouseY);
    virtual void VirtualSlot33();
    virtual void MousePressed();
    virtual void MouseReleased();
    virtual void VirtualSlot36();
    virtual UBOOL NativeKeyType(BYTE &iKey, TCHAR Unicode);
    virtual UBOOL NativeKeyEvent(BYTE &iKey, BYTE &State, FLOAT Delta);
    virtual void SetDims();
    virtual void CloneDims();
    virtual UBOOL SpecialHit();
    virtual void NativeInvalidate();
    virtual void MyTextLength();

    BYTE            MenuOwner[0x4];
    BYTE            MenuState;
    BYTE            unk_31[0x3];
    FString         IniDefault;
    FString         StyleName;
    BYTE            unk_4c[0x10];
    BITFIELD        unk_5c_0 : 3;
    BITFIELD        bVisible : 1;
    BYTE            FocusInstead[0x4];
    FString         Hint;
    BYTE            unk_70[0xb8];
    FScriptDelegate Delegate_128;
    BYTE            unk_130[0x60];

    void delegateSlot42()
    {
        ProcessDelegate(NAME_GUI_Delegate_ce84, &Delegate_128, 0, 0);
    }
};

class UGUIMultiComponent : public UGUIComponent {
public:
    virtual ~UGUIMultiComponent();
    virtual UGUIComponent *UnderCursor(FLOAT MouseX, FLOAT MouseY);
    virtual UBOOL NativeKeyType(BYTE &iKey, TCHAR Unicode);
    virtual UBOOL NativeKeyEvent(BYTE &iKey, BYTE &State, FLOAT Delta);
    virtual UBOOL SpecialHit();
    virtual void NativeInvalidate();

    TArray<UGUIComponent *> Controls;
    UGUIComponent          *FocusedControl;
};

// UGUIMultiComponent::NativeKeyEvent (RVA 0x159b70)
UBOOL UGUIMultiComponent::NativeKeyEvent(BYTE &iKey, BYTE &State, FLOAT Delta)
{
    if (FocusedControl && FocusedControl->NativeKeyEvent(iKey, State, Delta))
        return 1;

    if (MenuState != MSAT_Disabled)
        return UGUIComponent::NativeKeyEvent(iKey, State, Delta);

    return 0;
}

// UGUIMultiComponent::NativeKeyType (RVA 0x159bd0)
UBOOL UGUIMultiComponent::NativeKeyType(BYTE &iKey, TCHAR Unicode)
{
    if (FocusedControl && FocusedControl->NativeKeyType(iKey, Unicode))
        return 1;

    if (MenuState != MSAT_Focused)
        return UGUIComponent::NativeKeyType(iKey, Unicode);

    return 0;
}

// UGUIComponent::UnderCursor (inlined into UGUIMultiComponent::UnderCursor)
UGUIComponent *UGUIComponent::UnderCursor(FLOAT MouseX, FLOAT MouseY)
{
    if (bVisible && MenuState != MSAT_Disabled && PerformHitTest((INT)MouseX, (INT)MouseY))
        return this;

    return 0;
}

// UGUIMultiComponent::UnderCursor (RVA 0x159c20)
UGUIComponent *UGUIMultiComponent::UnderCursor(FLOAT MouseX, FLOAT MouseY)
{
    UGUIComponent *t;

    if (FocusedControl) {
        t = FocusedControl->UnderCursor(MouseX, MouseY);
        if (t)
            return t;
    }

    for (INT i = Controls.Num(); i > 0; i--) {
        if (Controls(i - 1)->bVisible && Controls(i - 1)->MenuState != MSAT_Disabled) {
            t = Controls(i - 1)->UnderCursor(MouseX, MouseY);
            if (t)
                return t;
        }
    }

    return UGUIComponent::UnderCursor(MouseX, MouseY);
}

// UGUIMultiComponent::NativeInvalidate (RVA 0x159cc0)
void UGUIMultiComponent::NativeInvalidate()
{
    delegateSlot42();
    if (FocusedControl)
        FocusedControl->NativeInvalidate();
}

// UGUIMultiComponent::SpecialHit (RVA 0x159d00)
UBOOL UGUIMultiComponent::SpecialHit()
{
    if (UGUIComponent::SpecialHit())
        return 1;

    for (INT i = 0; i < Controls.Num(); i++) {
        if (Controls(i) && Controls(i)->SpecialHit())
            return 1;
    }

    return 0;
}
