// versus_info_class_array_users.cpp -- ordinary callers of two array destructors
//
// The executable also destroys integer and string arrays from objects that were compiled without
// /GL, so the link keeps the ordinary member calling convention for their destructors.
#include "versus_member_array_types.h"

// Scaffolding for the link, not part of any unit.
void UseIntegerArray(TArray<INT> *Array) { Array->~TArray(); }
void UseStringArray(TArray<FString> *Array) { Array->~TArray(); }
