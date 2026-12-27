// array_destructor_users.cpp -- an ordinary caller of the array destructor, as context
#include "containers.h"

void DestroyStorage(FArray *Array)
{
    Array->~FArray();
}
