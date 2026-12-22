// versus_link_bss_base.cpp -- one named, zeroed datum, linked in as context
//
// A link-time unit names its function-local statics by their distance from the nearest named
// datum. Compiled without /GL, this file supplies one in the zeroed data.

int LinkBssBase;
int *Driver_LinkBssBase() { return &LinkBssBase; }
