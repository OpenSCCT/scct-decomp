// versus_gui_string_constructors.cpp -- constructors of the GUI script classes that hold arrays
// of strings
//
// The only work left to each constructor is its vtable, its parent and the element constructors
// of the string arrays, which leave the strings alone.
#include "versus_object_construction.h"

// An array member of a script class: the class object supplies its value.
template<class T> class TArrayNoInit : public TArray<T> {
public:
    TArrayNoInit() : TArray<T>(E_NoInit) {}
};

// GUI.GUI
class UGUI : public UObject {
public:
    UGUI() {}
    virtual ~UGUI();

    UObject *Controller;
};

// GUI.GUIStyles
class UGUIStyles : public UGUI {
public:
    UGUIStyles() {}
    virtual ~UGUIStyles();
    static void InternalConstructor(void *Storage);

    FStringNoInit KeyName;
    BYTE          unk_38[0x98 - 0x38];
    INT           BorderOffsets[4];
    FStringNoInit FontNames[5];
};

// GUI.GUIComponent
class UGUIComponent : public UGUI {
public:
    UGUIComponent() {}
    virtual ~UGUIComponent();

    BYTE unk_2c[0x190 - 0x2c];
};

// GUI.GUIListBase
class UGUIListBase : public UGUIComponent {
public:
    UGUIListBase() {}
    virtual ~UGUIListBase();

    BYTE unk_190[0x1d0 - 0x190];
};

// GUI.GUIVertList
class UGUIVertList : public UGUIListBase {
public:
    UGUIVertList() {}
    virtual ~UGUIVertList();
};

struct FMultiColumnSortData {
    FString SortString;
    INT     SortItem;
    ~FMultiColumnSortData();
};

// GUI.GUIMultiColumnList
class UGUIMultiColumnList : public UGUIVertList {
public:
    UGUIMultiColumnList();
    virtual ~UGUIMultiColumnList();
    static void InternalConstructor(void *Storage);

    UObject                           *ArrowUp;
    UObject                           *ArrowDown;
    DWORD                              ArrowColor;
    BITFIELD                           bDrawColumn : 1;
    BITFIELD                           bDrawArrow : 1;
    TArrayNoInit<FMultiColumnSortData> SortData;
    TArrayNoInit<INT>                  InvSortData;
    FStringNoInit                      ColumnHeadings[8];
    TArrayNoInit<FLOAT>                ColumnWidths;
    TArrayNoInit<FLOAT>                InitColumnPerc;
    FLOAT                              CellSpacing;
    INT                                SortColumn;
    BITFIELD                           SortDescending : 1;
    BITFIELD                           ExpandLastColumn : 1;
    BITFIELD                           bInitialised : 1;
    BITFIELD                           NeedsSorting : 1;
};

// UGUIMultiColumnList::UGUIMultiColumnList
UGUIMultiColumnList::UGUIMultiColumnList()
{
}

// GUI.Browser_Keys
class UBrowser_Keys : public UGUIMultiColumnList {
public:
    UBrowser_Keys() {}
    virtual ~UBrowser_Keys();
    static void InternalConstructor(void *Storage);

    FStringNoInit         KeyLabel[45];
    FStringNoInit         Alias[45];
    TArrayNoInit<UBOOL>   bSection;
    INT                   Key[45];
    FStringNoInit         KeyName[45];
    FStringNoInit         LKeyName[45];
    FStringNoInit         Description[45];
    INT                   OldKey[45];
    FStringNoInit         OldKeyName[45];
    INT                   KeyChanged[45];
    TArrayNoInit<BYTE>    RemoveKey;
    UObject              *DescLabel;
    BITFIELD              bSetNextKeyPress : 1;
    INT                   NewIndex;
    INT                   NewSubIndex;
    FStringNoInit         SectionStyleName;
    UObject              *SectionStyle;
};

// InternalConstructor
void UGUIStyles::InternalConstructor(void *Storage)
{
    new ((EInternal *)Storage) UGUIStyles;
}

// InternalConstructor
void UGUIMultiColumnList::InternalConstructor(void *Storage)
{
    new ((EInternal *)Storage) UGUIMultiColumnList;
}

// InternalConstructor
void UBrowser_Keys::InternalConstructor(void *Storage)
{
    new ((EInternal *)Storage) UBrowser_Keys;
}

// Scaffolding for the link, not part of the unit.
void Driver_GuiConstructors(void *Storage)
{
    UGUIStyles::InternalConstructor(Storage);
    UGUIMultiColumnList::InternalConstructor(Storage);
    UBrowser_Keys::InternalConstructor(Storage);
}
