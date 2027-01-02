// port_variable_members.cpp -- the members of the variable that has a port number for every context
#define CONTEXT_VARIABLE_FILE L"../../../.././src\\Core/PseudoGlobalVariable.h"
#include "context_variable_class.h"

namespace Quazal {

template class PseudoGlobalVariable<unsigned short>;

} // namespace Quazal
