// w4_item_0148.cpp -- UGUIList sorting (CompareListElem, FGUIListElem copy ctor, UGUIList::execSortList)

typedef unsigned char BYTE;
typedef int INT;
typedef unsigned long DWORD;
typedef DWORD UBOOL;
typedef unsigned short TCHAR;

extern "C" __declspec(dllimport) INT __cdecl _wcsicmp(const TCHAR *String1, const TCHAR *String2);
extern "C" __declspec(dllimport) void __cdecl qsort(
    void *Base,
    unsigned int Num,
    unsigned int Width,
    INT (__cdecl *Compare)(const void *, const void *));

struct FGuid;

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
    virtual UBOOL IsPendingKill();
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

    BYTE unk_4[0x24];
};

class FName {
public:
    INT Index;
};

struct FScriptDelegate {
    UObject *Object;
    FName FunctionName;
};

class FOutputDevice {
public:
    virtual void Serialize(const TCHAR *V, INT Event) = 0;
};

struct FFrame : public FOutputDevice {
    void *Node;
    UObject *Object;
    BYTE *Code;
    BYTE *Locals;
};

class FArray {
public:
    void *Data;
    INT ArrayNum;
    INT ArrayMax;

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
    const TCHAR *operator*() const { return ArrayNum ? (const TCHAR *)Data : L""; }
};

struct FGUIListElem {
    FString Item;
    UObject *ExtraData;
    FString ExtraStrData;
};

class UGUI : public UObject {
public:
    virtual ~UGUI();
    BYTE Controller[0x4];
};

class UGUIComponent : public UGUI {
public:
    virtual ~UGUIComponent();
    virtual void PreDraw();
    virtual void Draw();
    virtual void PerformHitTest();
    virtual void UpdateBounds();
    virtual void ActualWidth();
    virtual void ActualHeight();
    virtual void ActualLeft();
    virtual void ActualTop();
    virtual void SaveCanvasState();
    virtual void RestoreCanvasState();
    virtual void UnderCursor();
    virtual void VirtualSlot33();
    virtual void MousePressed();
    virtual void MouseReleased();
    virtual void VirtualSlot36();
    virtual void NativeKeyType();
    virtual void NativeKeyEvent();
    virtual void SetDims();
    virtual void CloneDims();
    virtual void SpecialHit();
    virtual void NativeInvalidate();
    virtual void MyTextLength();

    BYTE unk_2c[0x164];
};

class UGUIListBase : public UGUIComponent {
public:
    virtual ~UGUIListBase();
    virtual void DrawItem();

    BYTE unk_190[0x40];
};

class UGUIVertList : public UGUIListBase {
public:
    virtual ~UGUIVertList();
};

class UGUIList : public UGUIVertList {
public:
    virtual ~UGUIList();

    BYTE unk_1d0[0x4];
    TArray<FGUIListElem> Elements;
    BYTE bInComboBox[0x4];
    FScriptDelegate __CompareItem__Delegate;

    INT delegateCompareItem(FGUIListElem ElemA, FGUIListElem ElemB);
    void execSortList(FFrame &Stack, void *const Result);
};

// File-scope pointer holding the list currently being sorted by qsort (originally static).
extern UGUIList *GSortingList;

// CompareListElem -- qsort comparator for UGUIList::Elements (RVA 0x15e170)
INT __cdecl CompareListElem(const void *A, const void *B)
{
    const FGUIListElem *ElemA = (const FGUIListElem *)A;
    const FGUIListElem *ElemB = (const FGUIListElem *)B;
    if (GSortingList)
        return GSortingList->delegateCompareItem(*ElemA, *ElemB);
    return _wcsicmp(*ElemA->Item, *ElemB->Item);
}

// UGUIList::execSortList (RVA 0x15e290)
void UGUIList::execSortList(FFrame &Stack, void *const Result)
{
    Stack.Code++;
    if (__CompareItem__Delegate.Object && !__CompareItem__Delegate.Object->IsPendingKill())
        GSortingList = this;
    else
        GSortingList = 0;
    qsort(&Elements(0), Elements.Num(), sizeof(FGUIListElem), CompareListElem);
}

// Scaffolding for LTCG link, not part of the unit.
void Escape(void *);
void Driver_15e170(UGUIList *List, FFrame *Stack, void *Result)
{
    Escape(&GSortingList);
    List->execSortList(*Stack, Result);
}
