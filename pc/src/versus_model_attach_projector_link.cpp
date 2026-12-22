// versus_model_attach_projector_link.cpp -- FArray::Remove, linked in as context

#include "versus_model_attach_projector.h"

// FArray::Remove (versus-array-remove)
void FArray::Remove(INT Index, INT Count, INT ElementSize)
{
    if (Count) {
        memmove((BYTE *)Data + Index * ElementSize, (BYTE *)Data + (Index + Count) * ElementSize,
                (ArrayNum - Index - Count) * ElementSize);
        ArrayNum -= Count;
        if ((3 * ArrayNum < 2 * ArrayMax || (ArrayMax - ArrayNum) * ElementSize >= 16384)
            && (ArrayMax - ArrayNum > 64 || ArrayNum == 0)) {
            ArrayMax = ArrayNum;
            if (!ArrayNum) {
                GMalloc->Free(Data);
                Data = 0;
            } else
                Realloc(ElementSize);
        }
    }
}

// Scaffolding for the link: keeps the two calls out of line.
void (FArray::*GLinkRemove)(INT, INT, INT) = &FArray::Remove;
void (FArray::*GLinkEmpty)(INT, INT) = &FArray::Empty;
