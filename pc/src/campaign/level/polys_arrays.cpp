// polys_arrays.cpp -- the functions of the array of polygons that retail keeps as calls
#include "model.h"

// TTransArray::Empty: tells the undo buffer that all polygons go away. VIEW: it calls the function of the plain array,
// to be joined with containers.h.
template<> void TTransArray<FPoly>::Empty(INT Slack)
{
    if (GUndoBuffer)
        GUndoBuffer->SaveArray(Owner, (FArray *)this, 0, ArrayNum, -1, sizeof(FPoly), SerializeItem, DestructItem);
    TArray<FPoly>::Empty(Slack);
}

// The plain array gets another size or more elements.
template INT TTransArray<FPoly>::Add(INT Count);
template void TArray<FPoly>::Empty(INT Slack);
