// input/input_alias.h -- a named command of the input system
#ifndef VERSUS_INPUT_INPUT_ALIAS_H
#define VERSUS_INPUT_INPUT_ALIAS_H

#include "../core/string_no_init.h"
#include "../core/name.h"

// Engine.Input.InputAlias: the name and its command text. The constructor of UInput leaves both
// alone, since the configuration has filled them in.
struct FInputAlias {
    FName Alias;
    FStringNoInit Command;
};

#endif // VERSUS_INPUT_INPUT_ALIAS_H
