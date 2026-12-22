// versus_skeletal_archive_users.cpp -- ordinary users of the archive arrays, as link context
//
// Never a unit of its own. Retail destroys these arrays from objects outside the link-time code
// generation too, so their destructors keep the ordinary convention.
#include "versus_skeletal_archive_types.h"

void UseArchiveArrays(TArray<FVector> *Vectors, TArray<DWORD> *Words)
{
    Vectors->~TArray<FVector>();
    Words->~TArray<DWORD>();
}
