// register_event_names.cpp -- makes the names of the script events of the EchelonAI package
#include "ai_event_names.h"

// RegisterAIEventNames (0x5b3f0): makes the name of each script event from its text. The name is invented.
void RegisterAIEventNames()
{
    ECHELONAI_GetOpenDoorType = FName(L"GetOpenDoorType", FNAME_Intrinsic);
    ECHELONAI_LookForPlayer = FName(L"LookForPlayer", FNAME_Intrinsic);
}
