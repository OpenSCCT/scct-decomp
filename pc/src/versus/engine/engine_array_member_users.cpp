// engine_array_member_users.cpp -- ordinary callers of four array destructors, as context
#include "../core/member_array_types.h"

// Scaffolding for the link, not part of the units.
void UseIntegerArray(TArray<INT> *Array) { Array->~TArray(); }
void UseNameArray(TArray<FName> *Array) { Array->~TArray(); }
void UseByteArray(TArray<BYTE> *Array) { Array->~TArray(); }
void UseWordArray(TArray<_WORD> *Array) { Array->~TArray(); }
