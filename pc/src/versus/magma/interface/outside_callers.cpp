// outside_callers.cpp --

#include "../key_states.h"
#include "../magma_allocator.h"
#include "../fonts.h"

// DestroyImage
void DestroyImage(MgmImageKeyframe *Image)
{
    Image->MgmImageKeyframe::~MgmImageKeyframe();
}

// The Magma library itself releases counted pointers through this destructor, which keeps the
// pointer in ecx where the exception clean-up of FMagmaManager::Serialize passes it.

template class MgmReference<MgmFontBase>;
