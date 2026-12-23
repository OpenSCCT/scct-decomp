// versus_name_users.cpp -- an ordinary caller of small members of FName, linked in as context
//
// Compiled without /GL. Retail has such callers too, and one is enough to hold the two constructors
// and operator== to the ordinary member convention when everything else is generated at link time.
#include "versus_core_names.h"

void Escape(void *);

#pragma optimize("", off)
// The addresses of new names go where the link cannot follow them.
void EscapeNames(EName Name, UBOOL &Result)
{
    FName Empty;
    FName Known(Name);
    Result = Known == Empty;
    Escape(&Empty);
    Escape(&Known);
}
#pragma optimize("", on)
