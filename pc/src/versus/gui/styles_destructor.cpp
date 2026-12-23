// styles_destructor.cpp -- UGUIStyles::~UGUIStyles
//
// The destructor runs UObject::ConditionalDestroy before the members and the parent class
// are destroyed.
#include "../build.h"
#include "../core/containers.h"
#include "../core/string_no_init.h"
#include "../object/object_unmerged.h"
#include "list_types.h"
#include "../core/memory_operators.h"
#include "../object/object_destroy.h"

class UGUIFont;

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
