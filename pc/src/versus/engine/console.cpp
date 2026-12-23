// console.cpp -- UConsole: destruction
//
// The destructor of FStringNoInit (0xa79000) is out of line; the two arrays of history lines use it.
#include "interactions.h"
#include "../core/memory_operators.h"
#include "../object/object_destroy.h"

// UConsole::~UConsole
UConsole::~UConsole()
{
    ConditionalDestroy();
}
