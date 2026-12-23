// w4_item_0154.cpp -- Versus work item 0154 (RVA 0x160080)

#include "versus_build.h"
#include "unreal_containers.h"
typedef unsigned char BYTE;
typedef unsigned short _WORD;
typedef int INT;
typedef unsigned long DWORD;
typedef float FLOAT;
typedef double DOUBLE;
typedef DWORD UBOOL;
typedef DWORD BITFIELD;
typedef char ANSICHAR;
typedef unsigned short TCHAR;

struct FGuid;
struct FStateFrame;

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

    INT           Index;
    BYTE          unk_8[0x4];
    FStateFrame  *StateFrame;
    BYTE          unk_10[0xc];
    DWORD         ObjectFlags;
    BYTE          Name[0x4];
    class UClass *Class;
};

// GUI.GUI: 0x2c bytes, 22 virtual functions
class UGUI : public UObject {
public:
    virtual ~UGUI();

    BYTE Controller[0x4];
};

// GUI.GUIComponent: 0x190 bytes, 44 virtual functions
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
    virtual UBOOL MouseReleased();
    virtual void VirtualSlot36();
    virtual void NativeKeyType();
    virtual void NativeKeyEvent();
    virtual void SetDims();
    virtual void CloneDims();
    virtual void SpecialHit();
    virtual void NativeInvalidate();
    virtual void MyTextLength();

    BYTE    unk_2c[0x8];
    FString IniDefault;
    FString StyleName;
    BYTE    unk_4c[0x18];
    FString Hint;
    BYTE    unk_70[0x120];
};

// GUI.GUIMultiColumnListHeader: 0x19c bytes, 44 virtual functions
class UGUIMultiColumnListHeader : public UGUIComponent {
public:
    virtual ~UGUIMultiColumnListHeader();
    virtual UBOOL MouseReleased();

    BYTE MyList[0x4];
    INT  SizingCol;
    INT  ClickingCol;
};

// UGUIMultiColumnListHeader::MouseReleased (RVA 0x160080)
UBOOL UGUIMultiColumnListHeader::MouseReleased()
{
    UGUIComponent::MouseReleased();
    ClickingCol = -1;
    SizingCol = -1;
    return 1;
}
