// multi_column_list_header_mouse_hover.cpp -- UGUIMultiColumnListHeader::MouseHover

#include "../build.h"
#include "../../unreal_types.h"
#include "../core/unknown.h"
#include "../object/object.h"
#include "../core/containers.h"

struct FGuid;
struct FStateFrame;
class UClass;

class UGUIController : public UObject {
public:
    BYTE unk_28[0xca4];
    INT  MouseX;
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
    virtual UBOOL MouseHover();
    virtual void  NativeKeyType();
    virtual void  NativeKeyEvent();
    virtual void  SetDims();
    virtual void  CloneDims();
    virtual void  SpecialHit();
    virtual void  NativeInvalidate();
    virtual void  MyTextLength();

    BYTE    unk_2c[0x8];
    FString IniDefault;
    FString StyleName;
    BYTE    unk_4c[0x18];
    FString Hint;
    BYTE    unk_70[0x14];
    INT     MouseCursorIndex;
    BYTE    unk_88[0x108];
};

class UGUIMultiColumnList : public UGUIComponent {
public:
    BYTE          unk_190[0xc8];
    TArray<FLOAT> ColumnWidths;
};

class UGUIMultiColumnListHeader : public UGUIComponent {
public:
    virtual ~UGUIMultiColumnListHeader();
    virtual UBOOL MouseHover();

    UGUIMultiColumnList *MyList;
    BYTE                 unk_194[0x8];
};

// UGUIMultiColumnListHeader::MouseHover (vtable slot 36)
UBOOL UGUIMultiColumnListHeader::MouseHover()
{
    INT SizingCol = -1;
    FLOAT x = ActualLeft();

    for (INT i = 0; i < MyList->ColumnWidths.Num() && SizingCol == -1; i++) {
        x += MyList->ColumnWidths(i);
        if (x >= Controller->MouseX - 2.0f && x <= Controller->MouseX + 2.0f)
            SizingCol = i;
    }

    if (SizingCol != -1)
        MouseCursorIndex = 5;
    else
        MouseCursorIndex = 0;

    return 0;
}
