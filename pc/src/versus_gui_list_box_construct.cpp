// versus_gui_list_box_construct.cpp -- UmoListEditBox_GameMode::InternalConstructor
#include "versus_build.h"
#include "unreal_types.h"

enum EInternal { EC_Internal };
inline void *operator new(unsigned int, EInternal *Storage) { return Storage; }
inline void operator delete(void *, EInternal *) {}

// The base of every object. Its constructor only stores its vtable, 0x10c0d768.
class FUnknown {
public:
    FUnknown();
    virtual ~FUnknown();
};

class UObject : public FUnknown {
public:
    UObject() {}
    virtual ~UObject();

    BYTE unk_4[0x24];
};

// GUI.moListEditBox, with the members of its parents
class UmoListEditBox : public UObject {
public:
    UmoListEditBox() {}
    virtual ~UmoListEditBox();

    BYTE unk_28[0x200 - 0x28];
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
