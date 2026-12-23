// font_destructor.cpp -- UGUIFont::~UGUIFont
//
// GUI.GUIFont. Its members and their names are the script class's.
#include "../classes/gui_array_owners.h"
#include "../core/memory_operators.h"
#include "../object/object_destroy.h"
#include "../core/string_no_init.h"
#include "gui_core.h"

class UFont;

// UGUIFont::~UGUIFont
UGUIFont::~UGUIFont()
{
    ConditionalDestroy();
}

// Scaffolding for the link, not part of the unit.
void Driver_FontDestructor(UGUIFont *Font)
{
    Font->UGUIFont::~UGUIFont();
}
