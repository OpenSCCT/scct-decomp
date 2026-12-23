// multi_column_list_header_mouse_released.cpp -- UGUIMultiColumnListHeader::MouseReleased

#include "../build.h"
#include "../core/containers.h"
#include "../core/unknown.h"
#include "../object/object.h"

struct FGuid;
struct FStateFrame;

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

// UGUIMultiColumnListHeader::MouseReleased
UBOOL UGUIMultiColumnListHeader::MouseReleased()
{
    UGUIComponent::MouseReleased();
    ClickingCol = -1;
    SizingCol = -1;
    return 1;
}
