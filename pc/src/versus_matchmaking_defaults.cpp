// versus_matchmaking_defaults.cpp -- UMatchmakingSubsystem: requests the base class ignores
//
// The class is abstract. These virtual functions have an empty body in it, so all that is left of
// each is the destruction of its arguments by value, or an empty result.
#include "versus_gameservice.h"

// UMatchmakingSubsystem::JoinMatchWithIp
void UMatchmakingSubsystem::JoinMatchWithIp(INT Index, FString Address, FString Password)
{
}

// UMatchmakingSubsystem::BLIgnorePlayer; the linker folded BLUnIgnorePlayer into it
void UMatchmakingSubsystem::BLIgnorePlayer(FString Name)
{
    return;
}

// UMatchmakingSubsystem::GetFriendSearchedName
FString UMatchmakingSubsystem::GetFriendSearchedName()
{
    return "";
}

// Scaffolding for the link, not part of the units.
void Driver_MatchmakingDefaults(UMatchmakingSubsystem *Subsystem, const FString &Text)
{
    Subsystem->UMatchmakingSubsystem::JoinMatchWithIp(1, Text, Text);
    Subsystem->UMatchmakingSubsystem::BLIgnorePlayer(Text);
    FString Name = Subsystem->UMatchmakingSubsystem::GetFriendSearchedName();
}
