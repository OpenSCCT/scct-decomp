// versus_linker_destructor_users.cpp -- an ordinary caller of the package linker's destructor
//
// Compiled without /GL. Retail destroys linkers from ordinary code too, which leaves the object in
// ecx where unwind code passes it.
#include "versus_linker_tables.h"

void DestroyLinker(ULinker *Linker) { Linker->ULinker::~ULinker(); }
