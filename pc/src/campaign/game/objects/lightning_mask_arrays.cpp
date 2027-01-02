// lightning_mask_arrays.cpp -- the list of masks that a lightning keeps for its lights
// The names are those of the project's own array class.

#include "lightning.h"

// TArray<FMaskingArray>::Remove (0x3069e0) -- takes out a range of entries, each of which holds an
// array of its own. The name is the project's.
template void TArray<FMaskingArray>::Remove(INT Index, INT Count);
