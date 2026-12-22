// versus_static_mesh_serialize_users.cpp -- ordinary users of the index arrays, as link context
//
// Never a unit of its own. Retail destroys word arrays from objects outside the link-time code
// generation too, so their destructor keeps the ordinary convention.
#include "versus_static_mesh_archive_types.h"

void UseIndexArrays(TArray<_WORD> *Words)
{
    Words->~TArray<_WORD>();
}
