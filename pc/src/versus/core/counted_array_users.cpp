// counted_array_users.cpp -- ordinary callers of the array destructors, as context
//
// Compiled without /GL. Retail calls the destructors of TArray<TCHAR> (0xc4e0) and FArray (0x45d0)
// from ordinary objects too, which keeps the object in ecx where exception clean-up passes it.
#include "containers.h"

void DestroyStorage(FArray *Array)
{
    Array->~FArray();
}

void DestroyCharacters(TArray<TCHAR> *Array)
{
    Array->~TArray();
}
