/* base_module_users.cpp -- scaffolding for the link, not part of any unit
 *
 * Compiled without /GL: a call from ordinary code keeps the destructor's ordinary calling convention, as in retail. */
#include "base_module.h"

void DestroyBaseModule(ATL_BASE_MODULE *module)
{
    module->~ATL_BASE_MODULE();
}
