// versus_tazer_launcher_users.cpp -- ordinary callers of what the shot calls, linked in
// as context
//
// Compiled without /GL, so the link keeps the functions on the ordinary member convention.
#include "versus_tazer_launcher_layout.h"

UFunction *UseFunctionLookup(UObject *Object, FName Name)
{
    return Object->FindFunctionChecked(Name, 0);
}

void UseLevelTrace(ULevel *Level, FCheckResult &Hit, AActor *Actor, const FVector &End,
                   const FVector &Start, const FVector &Extent)
{
    Level->SingleLineCheck(Hit, Actor, End, Start, 0, Extent);
}
