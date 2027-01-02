// bone_chain_lists.cpp -- the chains of bones that reach for a place, as a list
#include "skeletal_views.h"

// TSArray<FIKBoneChain>::Empty: retail keeps it as a function of its own.
// VIEW: part of TSArray in core/containers.h, whose Empty does not end the elements.
template<> void TSArray<FIKBoneChain>::Empty(INT)
{
    for (INT i = 0; i < ArrayNum; i++)
        (&(*this)(i))->~FIKBoneChain();
    ArrayNum = 0;
    if (Data)
        GMalloc->Free(Data);
    Data = 0;
}

// TCopiedSArray<FIKBoneChain>::operator=
template<> TCopiedSArray<FIKBoneChain> &TCopiedSArray<FIKBoneChain>::operator=(const TCopiedSArray<FIKBoneChain> &Other)
{
    if (this != &Other) {
        Empty(Other.Num());
        for (INT i = 0; i < Other.ArrayNum; i++)
            new(*this) FIKBoneChain(Other(i));
    }
    return *this;
}
