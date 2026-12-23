// serialize_users.cpp -- ordinary users of the index arrays, as link context
#include "archive_types.h"

// UseIndexArrays
void UseIndexArrays(TArray<_WORD> *Words)
{
    Words->~TArray<_WORD>();
}
