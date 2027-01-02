// property_window_closing.cpp -- the end of the property windows
//
// The names are those of window.h and property_window.h.
#include "property_window_views.h"

// WProperties::~WProperties: destroys the window before its members go.
WProperties::~WProperties()
{
    DestroyOnce();
}

// WObjectProperties::~WObjectProperties: destroys the window before the line of its objects goes.
WObjectProperties::~WObjectProperties()
{
    DestroyOnce();
}

// FObjectConfigItem::~FObjectConfigItem: nothing of its own. The name of the class is an allocation tag.
FObjectConfigItem::~FObjectConfigItem()
{
}
