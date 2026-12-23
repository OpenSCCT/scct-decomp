// terminal_ends.cpp -- the terminal windows' destructors, for the link only
//
// Not recorded sources. The constructors' unwind code calls these destructors.
#include "../build.h"
#include "controls.h"

// WTerminalBase::~WTerminalBase
WTerminalBase::~WTerminalBase()
{
    MaybeDestroy();
}

// WTerminal::~WTerminal
WTerminal::~WTerminal()
{
    MaybeDestroy();
}
