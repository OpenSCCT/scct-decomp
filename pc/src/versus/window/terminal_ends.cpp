// terminal_ends.cpp -- the terminal windows' destructors, for the link only
//
// Not recorded sources. The units are versus-vd-5150 and versus-vd-52b0, whose files name the
// classes otherwise. The constructors' unwind code calls these destructors.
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
