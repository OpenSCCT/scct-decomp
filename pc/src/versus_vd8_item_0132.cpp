// w4_item_0132.cpp -- UGUIComponent::ActualLeft (Versus RVA 0x159120)

typedef unsigned char BYTE;
typedef int INT;
typedef unsigned long DWORD;
typedef DWORD UBOOL;
typedef DWORD BITFIELD;
typedef float FLOAT;
typedef unsigned short TCHAR;

struct FGuid;
struct FStateFrame;
class UClass;
class UGUIController;
class UInteractionMaster;
class UClient;
class UViewport;

class FArray {
public:
    void *Data;
    INT   ArrayNum;
    INT   ArrayMax;

    INT Num() const { return ArrayNum; }
};

template<class T> class TArray : public FArray {
public:
    T &operator()(INT i) { return ((T *)Data)[i]; }
};

class FString : public TArray<TCHAR> {
public:
    FString();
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
    virtual void ProcessEvent();
    virtual void ProcessDelegate();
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

class UViewport : public UObject {
public:
    BYTE unk_28[0x78];
    INT  SizeX;
    INT  SizeY;
};

class UClient : public UObject {
public:
    BYTE                unk_28[0x4];
    TArray<UViewport *> Viewports;
};

class UInteractionMaster : public UObject {
public:
    UClient *Client;
};

class UGUIController : public UObject {
public:
    BYTE                unk_28[0x8];
    UInteractionMaster *Master;
};

class UGUI : public UObject {
public:
    virtual ~UGUI();

    UGUIController *Controller;
};

class UGUIComponent : public UGUI {
public:
    virtual ~UGUIComponent();
    virtual void  PreDraw();
    virtual void  Draw();
    virtual void  PerformHitTest();
    virtual void  UpdateBounds();
    virtual FLOAT ActualWidth();
    virtual FLOAT ActualHeight();
    virtual FLOAT ActualLeft();
    virtual FLOAT ActualTop();
    virtual void  SaveCanvasState();
    virtual void  RestoreCanvasState();
    virtual void  UnderCursor();
    virtual void  VirtualSlot33();
    virtual void  MousePressed();
    virtual void  MouseReleased();
    virtual void  VirtualSlot36();
    virtual void  NativeKeyType();
    virtual void  NativeKeyEvent();
    virtual void  SetDims();
    virtual void  CloneDims();
    virtual void  SpecialHit();
    virtual void  NativeInvalidate();
    virtual void  MyTextLength();

    UGUIComponent *MenuOwner;
    BYTE           unk_30[0x4];
    FString        IniDefault;
    FString        StyleName;
    BYTE           unk_4c[0x10];
    BITFIELD       bBoundToParent : 1;
    BITFIELD       bScaleToParent : 1;
    BYTE           FocusInstead[0x4];
    FString        Hint;
    FLOAT          WinTop;
    FLOAT          WinLeft;
    FLOAT          WinWidth;
    FLOAT          WinHeight;
};

// UGUIComponent::ActualLeft
FLOAT UGUIComponent::ActualLeft()
{
    if (!Controller || !Controller->Master || !Controller->Master->Client ||
        !Controller->Master->Client->Viewports.Num() || !Controller->Master->Client->Viewports(0))
        return 0.0f;

    if (WinLeft <= 1.0f) {
        if (bBoundToParent && MenuOwner)
            return MenuOwner->ActualLeft() + MenuOwner->ActualWidth() * WinLeft;
        else
            return Controller->Master->Client->Viewports(0)->SizeX * WinLeft;
    } else {
        if (bBoundToParent && MenuOwner)
            return MenuOwner->ActualLeft() + WinLeft;
        else
            return WinLeft;
    }
}
