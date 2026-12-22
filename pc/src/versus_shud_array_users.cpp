// versus_shud_array_users.cpp -- ordinary callers of two functions of the SHud arrays
//
// Scaffolding for the link, not retail code: invented callers compiled without /GL. They make the
// link keep the ordinary member convention the two functions have in the executable. Why the
// executable keeps it is not known.
#include "versus_shud_members.h"

void UseStringArray(TArray<FString> *Array) { Array->~TArray(); }
void UseMessageArray(TArray<FStackedMessage> *Array) { Array->Remove(0, 1); }
