// versus_gui_multicolumn_list_destructors.cpp -- destructors of GUIMultiColumnList and its
// key-binding list subclass
//
// Each destructor runs UObject::ConditionalDestroy before the members and the parent class
// are destroyed.
#include "versus_core_math.h"
#include "versus_build.h"
#include "unreal_containers.h"
#include "versus_unreal_object.h"
#include "versus_ltcg.h"
#include "versus_memory_operators.h"

class UMaterial;
class UGUIController;

// A string member of a script-declared class. Its destructor is the compiler's own and only
// forwards to FString::~FString; an array of them is destroyed through that forwarder.
class FStringNoInit : public FString {
};

// The parent classes, by registered size. versus_gui_list_types.h declares their members; it
// also declares UGUIMultiColumnList without its destructor, so this unit cannot include it.
class UGUI : public UObject {
public:
    virtual ~UGUI();

    UGUIController *Controller;
};

class UGUIComponent : public UGUI {
public:
    virtual ~UGUIComponent();

    BYTE unk_2c[0x190 - 0x2c];
};

class UGUIListBase : public UGUIComponent {
public:
    virtual ~UGUIListBase();

    BYTE unk_190[0x1d0 - 0x190];
};

class UGUIVertList : public UGUIListBase {
public:
    virtual ~UGUIVertList();
};

struct FMultiColumnSortData {
    FString SortString;
    INT     SortItem;
};

// GUI.GUIMultiColumnList: 0x27c bytes
class UGUIMultiColumnList : public UGUIVertList {
public:
    virtual ~UGUIMultiColumnList();

    UMaterial                       *ArrowUp, *ArrowDown;
    FColor                           ArrowColor;
    DWORD                            bDrawColumn : 1;
    DWORD                            bDrawArrow : 1;
    TArrayLtcg<FMultiColumnSortData> SortData;
    TArray<INT>                      InvSortData;
    FStringNoInit                    ColumnHeadings[8];
    TArrayLtcg<FLOAT>                ColumnWidths;
    TArrayLtcg<FLOAT>                InitColumnPerc;
    FLOAT                            CellSpacing;
    INT                              SortColumn;
    DWORD                            SortDescending : 1;
    DWORD                            ExpandLastColumn : 1;
    DWORD                            bInitialised : 1;
    DWORD                            NeedsSorting : 1;
};

// guess: GUI.Browser_Keys, the list of key bindings (45 entries per array). The class whose
// vtable is at RVA 0x3028b0; its registered size is not checked here.
class UBrowser_Keys : public UGUIMultiColumnList {
public:
    virtual ~UBrowser_Keys();

    FStringNoInit         unk_27c[45];
    FStringNoInit         unk_498[45];
    TArrayLtcg<UnkType_4> unk_6b4;
    BYTE                  unk_6c0[0xb4];
    FStringNoInit         unk_774[45];
    FStringNoInit         unk_990[45];
    FStringNoInit         unk_bac[45];
    BYTE                  unk_dc8[0xb4];
    FStringNoInit         unk_e7c[45];
    BYTE                  unk_1098[0xb4];
    TArray<BYTE>          RemoveKey;
    BYTE                  unk_1158[0x10];
    FString               SectionStyleName;
};

// UGUIMultiColumnList::~UGUIMultiColumnList
UGUIMultiColumnList::~UGUIMultiColumnList()
{
    ConditionalDestroy();
}

// UBrowser_Keys::~UBrowser_Keys
UBrowser_Keys::~UBrowser_Keys()
{
    ConditionalDestroy();
}
