// versus_window_properties_ends.cpp -- the property window's destructor, for the link only
//
// Not a recorded source. The unit is versus-vd-5c20, whose file names the class otherwise. The
// unwind code of the derived windows' constructors calls this destructor.
#include "versus_build.h"
#include "versus_window_properties.h"

// WProperties::~WProperties
WProperties::~WProperties()
{
    MaybeDestroy();
}
