// pointer_users.cpp -- the library's own copy of a font reference, as context
//
// Compiled without /GL. The Magma library itself releases counted pointers through this
// destructor (0x2a6d40), which keeps the pointer in ecx where the exception clean-up of
// FMagmaManager::Serialize passes it.
#include "../magma_allocator.h"
#include "../fonts.h"

template class MgmReference<MgmFontBase>;
