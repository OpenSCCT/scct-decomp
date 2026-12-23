// versus_gui_list_box_construct.cpp -- UmoListEditBox_GameMode::InternalConstructor
//
// No constructor in this chain does more than install its table. The compiler expands them until its
// limit for nested inline calls is reached: FUnknown's, the ninth, stays a call, and its body is
// emitted here.
#include "versus_build.h"
#include "unreal_types.h"
#include "versus_core_unknown.h"

enum EInternal { EC_Internal };
inline void *operator new(unsigned int, EInternal *Storage) { return Storage; }
inline void operator delete(void *, EInternal *) {}

class UObject : public FUnknown {
public:
    UObject() {}
    virtual ~UObject();

    BYTE unk_4[0x28 - 0x4];
};

// GUI.GUI: 0x2c bytes
class UGUI : public UObject {
public:
    UGUI() {}
    virtual ~UGUI();

    BYTE unk_28[0x2c - 0x28];
};

// GUI.GUIComponent: 0x190 bytes
class UGUIComponent : public UGUI {
public:
    UGUIComponent() {}
    virtual ~UGUIComponent();

    BYTE unk_2c[0x190 - 0x2c];
};

// GUI.GUIMultiComponent: 0x1a0 bytes
class UGUIMultiComponent : public UGUIComponent {
public:
    UGUIMultiComponent() {}
    virtual ~UGUIMultiComponent();

    BYTE unk_190[0x1a0 - 0x190];
};

// GUI.GUIMenuOption: 0x1e4 bytes
class UGUIMenuOption : public UGUIMultiComponent {
public:
    UGUIMenuOption() {}
    virtual ~UGUIMenuOption();

    BYTE unk_1a0[0x1e4 - 0x1a0];
};

// GUI.moEditBox: 0x1ec bytes
class UmoEditBox : public UGUIMenuOption {
public:
    UmoEditBox() {}
    virtual ~UmoEditBox();

    BYTE unk_1e4[0x1ec - 0x1e4];
};

// GUI.moListEditBox: 0x200 bytes
class UmoListEditBox : public UmoEditBox {
public:
    UmoListEditBox() {}
    virtual ~UmoListEditBox();

    BYTE unk_1ec[0x200 - 0x1ec];
};

// GUI.moListEditBox_GameMode
class UmoListEditBox_GameMode : public UmoListEditBox {
public:
    UmoListEditBox_GameMode() {}
    virtual ~UmoListEditBox_GameMode();
    static void InternalConstructor(void *Storage);
};

// UmoListEditBox_GameMode::InternalConstructor
void UmoListEditBox_GameMode::InternalConstructor(void *Storage)
{
    new ((EInternal *)Storage) UmoListEditBox_GameMode;
}
