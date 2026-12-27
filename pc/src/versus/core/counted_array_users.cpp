// counted_array_users.cpp -- ordinary callers of the array destructors, as context
#include "containers.h"

void DestroyStorage(FArray *Array)
{
    Array->~FArray();
}

void DestroyCharacters(TArray<TCHAR> *Array)
{
    Array->~TArray();
}
