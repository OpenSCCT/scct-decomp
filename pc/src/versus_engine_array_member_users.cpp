// versus_engine_array_member_users.cpp -- ordinary callers of four array destructors, as context
//
// Compiled without /GL. The executable also destroys these arrays from ordinary objects, so the
// link keeps the member calling convention for their destructors.
#include "versus_member_array_types.h"

// Scaffolding for the link, not part of any unit.
void UseIntegerArray(TArray<INT> *Array) { Array->~TArray(); }
void UseNameArray(TArray<FName> *Array) { Array->~TArray(); }
void UseByteArray(TArray<BYTE> *Array) { Array->~TArray(); }
void UseWordArray(TArray<_WORD> *Array) { Array->~TArray(); }
