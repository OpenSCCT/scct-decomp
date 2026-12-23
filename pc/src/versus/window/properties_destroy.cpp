// properties_destroy.cpp -- the destructors of the two kinds of property window
//
// Each closes its window. The item that heads the tree and the common property window go after it.
#include "../build.h"
#include "properties.h"

// WObjectProperties::~WObjectProperties
WObjectProperties::~WObjectProperties()
{
    MaybeDestroy();
}

// WConfigProperties::~WConfigProperties
WConfigProperties::~WConfigProperties()
{
    MaybeDestroy();
}

// Scaffolding for the link, not part of the unit.
void Driver_WindowPropertiesDestroy(WObjectProperties *Objects, WConfigProperties *Config)
{
    Objects->WObjectProperties::~WObjectProperties();
    Objects[1].WObjectProperties::~WObjectProperties();
    Config->WConfigProperties::~WConfigProperties();
    Config[1].WConfigProperties::~WConfigProperties();
}
