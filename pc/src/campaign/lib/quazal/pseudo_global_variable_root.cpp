// pseudo_global_variable_root.cpp -- what all pseudo global variables have in common
#include "pseudo_global_variable.h"

namespace Quazal {

// PseudoGlobalVariableRoot::Allocate -- gives every variable room for these contexts. The name is invented.
void PseudoGlobalVariableRoot::Allocate(unsigned int count)
{
    s_contextCount = count;
    PseudoGlobalVariableList::s_list.AllocateContexts();
}

// PseudoGlobalVariableRoot::Free -- leaves the variables with the first context. The name is invented.
void PseudoGlobalVariableRoot::Free()
{
    PseudoGlobalVariableList::s_list.FreeContexts();
    s_contextCount = 1;
}

// PseudoGlobalVariableRoot::ResetAll -- gives every variable its first value. The name is invented.
void PseudoGlobalVariableRoot::ResetAll(unsigned int context)
{
    PseudoGlobalVariableList::s_list.ResetContext(context);
}

// PseudoGlobalVariableRoot::GetContextCount -- the number of contexts. The name is invented.
unsigned int PseudoGlobalVariableRoot::GetContextCount()
{
    return s_contextCount;
}

} // namespace Quazal
