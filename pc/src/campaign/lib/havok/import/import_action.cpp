// import_action.cpp -- the base of the actions in a Havok 1 .hke file
//
// The names of the functions are invented.
#include "import_actions.h"

// Constructor.
hkImportAction::hkImportAction(hkImportSubspace* subspace)
{
    m_subspace = subspace;
}

// Destructor.
hkImportAction::~hkImportAction()
{
}
