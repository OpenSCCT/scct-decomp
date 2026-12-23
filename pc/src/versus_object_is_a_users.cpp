// versus_object_is_a_users.cpp -- ordinary callers of UObject::IsA, linked in as context
//
// Never a unit of its own. Compiled without /GL, so the link keeps the function on the calling
// convention its class declares, as in retail.
#define VERSUS_VECTOR_IS_ZERO_CALLED   // retail calls the copy out of line
#include "versus_sbase_actor_layout.h"

UBOOL UseIsA(UObject **Objects, UClass **Classes)
{
    return Objects[0]->IsA(Classes[0]) + Objects[1]->IsA(Classes[1]);
}
