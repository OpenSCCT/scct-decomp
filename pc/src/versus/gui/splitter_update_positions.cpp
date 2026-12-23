// w4_item_0151.cpp -- Versus GUI splitter position update (RVA 0x15f390)

#include "../build.h"
#include "../../unreal_types.h"
#include "../core/unknown.h"
#include "../object/object.h"

struct FGuid;
struct FFrame;
struct FStateFrame;
class UClass;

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

class UGUI : public UObject {
public:
    virtual ~UGUI();

    BYTE Controller[0x4];
};

class UGUIComponent : public UGUI {
public:
    virtual ~UGUIComponent();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual FLOAT ActualWidth();
    virtual FLOAT ActualHeight();
    virtual FLOAT ActualLeft();
    virtual FLOAT ActualTop();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    // Sets child component bounds (width, height, left, top).
    virtual void VirtualSlot39(FLOAT Width, FLOAT Height, FLOAT Left, FLOAT Top);
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();

    BYTE     unk_2c[0x8];
    FString  IniDefault;
    FString  StyleName;
    BYTE     unk_4c[0x10];
    // Bit 3 of flags at 0x5c; exact UnrealScript property name not yet verified.
    BITFIELD bBoundToParent : 1;
    BITFIELD bScaleToParent : 1;
    BITFIELD bHasFocus : 1;
    BITFIELD unk_5c_bit3 : 1;
    BYTE     FocusInstead[0x4];
    FString  Hint;
    BYTE     unk_70[0x120];
};

class UGUIMultiComponent : public UGUIComponent {
public:
    virtual ~UGUIMultiComponent();

    TArray<UGUIComponent *> Controls;
    BYTE                    FocusedControl[0x4];
};

class UGUIPanel : public UGUIMultiComponent {
public:
    virtual ~UGUIPanel();

    BYTE unk_1a0[0x8];
};

enum EGUISplitterType {
    SPLIT_Vertical   = 0,
    SPLIT_Horizontal = 1
};

class UGUISplitter : public UGUIPanel {
public:
    virtual ~UGUISplitter();

    BYTE  SplitOrientation;
    FLOAT SplitPosition;
    BYTE  unk_1b0[0x4];
    FLOAT SplitAreaSize;

    void SplitterUpdatePositions();
};

// UGUISplitter::SplitterUpdatePositions (RVA 0x15f390)
void UGUISplitter::SplitterUpdatePositions()
{
    if (!unk_5c_bit3)
        return;

    if (Controls.Num() < 2)
        return;

    if (Controls(0) == 0 || Controls(1) == 0)
        return;

    FLOAT W = ActualWidth();
    FLOAT H = ActualHeight();

    switch (SplitOrientation) {
    case SPLIT_Vertical: {
        FLOAT H1 = (H - SplitAreaSize) * SplitPosition;
        Controls(0)->VirtualSlot39(W, H1, 0.0f, 0.0f);
        Controls(1)->VirtualSlot39(W, H - H1 - SplitAreaSize, 0.0f, H1 + SplitAreaSize);
        break;
    }
    case SPLIT_Horizontal: {
        FLOAT W1 = (W - SplitAreaSize) * SplitPosition;
        Controls(0)->VirtualSlot39(W1, H, 0.0f, 0.0f);
        Controls(1)->VirtualSlot39(W - W1 - SplitAreaSize, H, W1 + SplitAreaSize, 0.0f);
        break;
    }
    }
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_15f390(UGUISplitter *Splitter)
{
    Escape(Splitter);
    Splitter->SplitterUpdatePositions();
}
