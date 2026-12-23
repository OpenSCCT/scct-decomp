// versus_gui_styles_destructor.cpp -- UGUIStyles::~UGUIStyles
//
// The destructor runs UObject::ConditionalDestroy before the members and the parent class
// are destroyed.
#include "versus_build.h"
#include "unreal_containers.h"
#include "versus_unreal_object.h"
#include "versus_gui_list_types.h"
#include "versus_memory_operators.h"

class UGUIFont;

// A string member of a script-declared class. Its destructor is the compiler's own and only
// forwards to FString::~FString; an array of them is destroyed through that forwarder.
class FStringNoInit : public FString {
};

// GUI.GUIStyles. GUI.u declares five entries for each menu state array.
class UGUIStyles : public UGUI {
public:
    virtual ~UGUIStyles();

    FString         KeyName;
    BYTE            RStyles[5];
    UMaterial      *Images[5];
    BYTE            ImgStyle[5];
    FColor          FontColors[5], ImgColors[5];
    UGUIFont       *Fonts[5];
    INT             BorderOffsets[4];
    FStringNoInit   FontNames[5];
    DWORD           CatchCorners : 1;
    DWORD           CheckTRCButton : 1;
    DWORD           bRegistered : 1;
    FScriptDelegate __OnDraw__Delegate, __OnDrawText__Delegate;
};

// UGUIStyles::~UGUIStyles
UGUIStyles::~UGUIStyles()
{
    ConditionalDestroy();
}
