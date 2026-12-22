// versus_shud_array_users.cpp -- ordinary callers of two functions of the SHud arrays
//
// The executable also reaches these functions from objects that were compiled without /GL, so
// the link keeps the ordinary member calling convention for them.
#include "versus_shud_members.h"

void UseStringArray(TArray<FString> *Array) { Array->~TArray(); }
void UseMessageArray(TArray<FStackedMessage> *Array) { Array->Remove(0, 1); }
