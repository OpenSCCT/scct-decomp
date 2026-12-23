// input_alias.h -- a named command of the input system (Versus)
#ifndef VERSUS_INPUT_INPUT_ALIAS_H
#define VERSUS_INPUT_INPUT_ALIAS_H

// Engine.Input.InputAlias. The includer brings FName and FString.

// One 0x10-byte alias slot: the alias name and its command text.
struct FInputAlias {
    FName Alias;
    FString Command;
};

#endif
