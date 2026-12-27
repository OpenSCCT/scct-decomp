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
#include "gui_core.h"

class UGUIFont;

// UGUIStyles::~UGUIStyles
UGUIStyles::~UGUIStyles()
{
    ConditionalDestroy();
}
