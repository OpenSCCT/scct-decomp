// outside_callers.cpp --

#include "archive_types.h"
#include "../core/containers.h"
#include "../render/raw_streams.h"

// UseIndexArrays
void UseIndexArrays(TArray<_WORD> *Words)
{
    Words->~TArray<_WORD>();
}

// Compiled without link-time code generation, as other retail objects that hold an index buffer
// are, so both destructors keep their ordinary convention.

// Scaffolding for the link, not part of any unit.
void DestroyIndexBuffer(FRawIndexBuffer *Buffer, TArray<unsigned short> *Indices)
{
    Buffer->~FRawIndexBuffer();
    Indices->~TArray();
}
void (*GDestroyIndexBuffer)(FRawIndexBuffer *, TArray<unsigned short> *) = &DestroyIndexBuffer;
