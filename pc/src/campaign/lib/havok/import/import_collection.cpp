// import_collection.cpp -- the base of the groups of bodies in a Havok 1 .hke file
//
// The names of the functions are invented.
#include "import_collections.h"

// Constructor.
hkImportCollection::hkImportCollection(hkImportSubspace* subspace)
{
    m_subspace = subspace;
}

// Destructor.
hkImportCollection::~hkImportCollection()
{
}
