// versus_link_data_base.cpp -- one named, initialised datum, linked in as context
//
// A link-time unit names each unpooled string literal by its distance from the nearest named
// datum. Compiled without /GL and listed first, this file supplies that datum for units that
// have no initialised data of their own.

int LinkDataBase = 1;
int *Driver_LinkDataBase() { return &LinkDataBase; }
