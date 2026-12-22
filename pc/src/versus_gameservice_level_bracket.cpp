// versus_gameservice_level_bracket.cpp -- the bracket of a match's level
#include "versus_gameservice.h"

// UGameServiceSubsystem::GetLevelBracket: found matches are sorted by it.
INT UGameServiceSubsystem::GetLevelBracket(INT Level)
{
    if (Level < 150)
        return 0;
    return Level >= 999 ? 2 : 1;
}

// Scaffolding for the link, not part of the unit.
INT Driver_LevelBracket(UGameServiceSubsystem *Service, FGameServiceMatch *Found)
{
    return Service->GetLevelBracket(Found[1].unk_18) + Service->GetLevelBracket(Found[2].unk_18);
}
