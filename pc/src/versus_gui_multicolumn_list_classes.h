// versus_gui_multicolumn_list_classes.h -- GUIMultiColumnList and its list of key bindings
//
// Member names and offsets are those of the script package GUI.
#ifndef VERSUS_GUI_MULTICOLUMN_LIST_CLASSES_H
#define VERSUS_GUI_MULTICOLUMN_LIST_CLASSES_H

#include "versus_object_construction.h"

// An array member of a script class. The compiler writes its destructor.
template<class T> class TArrayNoInit : public TArray<T> {
public:
    TArrayNoInit() : TArray<T>(E_NoInit) {}
};

// GUI.GUI
class UGUI : public UObject {
public:
    virtual ~UGUI();

    UObject *Controller;
};

// GUI.GUIComponent
class UGUIComponent : public UGUI {
public:
    virtual ~UGUIComponent();

    BYTE unk_2c[0x190 - 0x2c];
};

// GUI.GUIListBase
class UGUIListBase : public UGUIComponent {
public:
    virtual ~UGUIListBase();

    BYTE unk_190[0x1d0 - 0x190];
};

// GUI.GUIVertList
class UGUIVertList : public UGUIListBase {
public:
    virtual ~UGUIVertList();
};

struct FMultiColumnSortData {
    FString SortString;
    INT     SortItem;
};

// GUI.GUIMultiColumnList
class UGUIMultiColumnList : public UGUIVertList {
public:
    virtual ~UGUIMultiColumnList();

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

// GUI.Browser_Keys
class UBrowser_Keys : public UGUIMultiColumnList {
public:
    virtual ~UBrowser_Keys();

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

#endif
