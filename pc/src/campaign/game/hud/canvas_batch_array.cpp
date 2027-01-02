// canvas_batch_array.cpp -- the array of batches, one for each page of a font, that the scaled text fills
#include "../../render/canvas_batches.h"

// TArray<FCanvasUtil>::Remove (0x3334a0): destroys elements and closes the gap. The caller is the array's destructor.
template void TArray<FCanvasUtil>::Remove(INT Index, INT Count);

// operator new(TArray<FCanvasUtil>) (0x333110): room for one more batch at the end of the array.
template void *operator new<FCanvasUtil>(unsigned int, TArray<FCanvasUtil> &Array);
