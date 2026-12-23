// gui_array_owners.h -- GUI script classes with the arrays and strings they own
//
// Member names, element types and offsets are those of the script package GUI. Parent classes list
// the size the executable gives them, not their members.
#ifndef VERSUS_CLASSES_GUI_ARRAY_OWNERS_H
#define VERSUS_CLASSES_GUI_ARRAY_OWNERS_H

#include "../core/member_array_types.h"

// The array and string members of a script class. The class object gives them their values. The
// compiler writes the destructor.
template<class T> class TArrayNoInit : public TArray<T> {
public:
    TArrayNoInit();
};

class FStringNoInit : public FString {
public:
    FStringNoInit();
};

class UGUIComponent;
class UGUIFont;
class UGUIPage;
class UGUIStyles;
class UGUITabButton;
class UMaterial;

class UGUIMultiComponent : public UObject {
public:
    virtual ~UGUIMultiComponent();
    BYTE unk_28[0x1a0 - 0x28];
};

class UGUITabControl : public UGUIMultiComponent {
public:
    virtual ~UGUITabControl();

    BYTE                          unk_1a0[0x1a4 - 0x1a0];
    TArrayNoInit<UGUITabButton *> TabStack;
    BYTE                          unk_1b0[0x1b4 - 0x1b0];
    FStringNoInit                 BackgroundStyleName;
};

class UGUIPage : public UGUIMultiComponent {
public:
    virtual ~UGUIPage();

    BYTE                          unk_1a0[0x1b8 - 0x1a0];
    FStringNoInit                 ButtonA;
    FStringNoInit                 ButtonB;
    FStringNoInit                 ButtonY;
    FStringNoInit                 ButtonX;
    BYTE                          unk_1e8[0x1fc - 0x1e8];
    TArrayNoInit<UGUIComponent *> Timers;
    BYTE                          unk_208[0x280 - 0x208];
    FStringNoInit                 TitlePage;
};

// Its destructor is at RVA 0xab4c0.
class UBaseGUIController : public UObject {
public:
    virtual ~UBaseGUIController();
    BYTE unk_28[0xc50 - 0x28];
};

class UGUIController : public UBaseGUIController {
public:
    virtual ~UGUIController();

    FStringNoInit              serverSaidInvalidCdKey;
    FStringNoInit              portAlreadyUsed1;
    FStringNoInit              portAlreadyUsed2;
    TArrayNoInit<UGUIPage *>   MenuStack;
    BYTE                       unk_c80[0xc84 - 0xc80];
    TArrayNoInit<UGUIFont *>   FontStack;
    TArrayNoInit<UGUIStyles *> StyleStack;
    TArrayNoInit<FName>        StyleNames;
    TArrayNoInit<UMaterial *>  MouseCursors;
    TArrayNoInit<FVector>      MouseCursorOffset;
    TArrayNoInit<UGUIPage *>   PersistentStack;
    BYTE                       unk_ccc[0xd24 - 0xccc];
    FStringNoInit              GameResolution;
    BYTE                       unk_d30[0xd54 - 0xd30];
    TArrayNoInit<FString>      StateGame;
    BYTE                       unk_d60[0xd64 - 0xd60];
    FStringNoInit              CorruptedMap;
    FStringNoInit              CorruptedLegend;
    FStringNoInit              MissingMap;
    FStringNoInit              ServerFull;
    FStringNoInit              Kicked;
    FStringNoInit              Banned;
    FStringNoInit              NeedPassword;
    FStringNoInit              WrongPassword;
    TArrayNoInit<FString>      NameMode;
    TArrayNoInit<FString>      TextSpy;
    TArrayNoInit<FString>      TextSentry;
    TArrayNoInit<UMaterial *>  ImageMode;
    FStringNoInit              ErrVersionMisMatch;
    FStringNoInit              ErrPunkMisMatch;
    BYTE                       unk_e0c[0xe74 - 0xe0c];
    FStringNoInit              CreateMatchWantedPassWord;
    FStringNoInit              CreateMatchWantedName;
};

#endif
