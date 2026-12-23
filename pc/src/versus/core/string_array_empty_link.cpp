// string_array_empty_link.cpp -- emptying an array of strings, linked in as context
//
// Never a unit of its own: the body follows the unit versus-vd-c660.
#include "../game/mission/player_profile_files.h"

void TArray<FString>::Empty(INT Slack)
{
    for (INT i = 0; i < ArrayNum; i++)
        (*this)(i).~FString();
    FStringArrayBase::Empty(sizeof(FString), Slack);
}
