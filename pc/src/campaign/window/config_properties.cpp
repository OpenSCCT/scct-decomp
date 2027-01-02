// config_properties.cpp -- the making of the window for the preferences
#include "config_properties_views.h"

// WConfigProperties::WConfigProperties: the lines hang below one heading, which carries the title. The name of the
// class is an allocation tag of the executable.
WConfigProperties::WConfigProperties(FName InPersistentName, const TCHAR *InTitle)
    : WProperties(InPersistentName, 0), Root(FPreferencesInfo(), this, 0)
{
    Root.Prefs.Caption = InTitle;
}
