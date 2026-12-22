// versus_input_key_name.cpp -- UInput: the name of a key
#include "versus_input_commands.h"

// An empty text that retail keeps in zeroed data, apart from the pooled literals.
extern const TCHAR EmptyText[];

// UInput::GetKeyName: the enumeration's name for the key, without its "IK_" prefix.
const TCHAR *UInput::GetKeyName(EInputKey Key) const
{
    if (Key >= 0 && Key < IK_MAX)
        if (appStrlen(*InputKeys->Names(Key)) > 3)
            return *InputKeys->Names(Key) + 3;
    return EmptyText;
}
