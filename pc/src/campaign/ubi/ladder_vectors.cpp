// ladder_vectors.cpp -- the lists in the answer to a ladder request

#include "ladder_results.h"

template class _STL::vector<CLadderResults::CLadderEntry,
    ExtAlloc::Allocator<CLadderResults::CLadderEntry> >;
template class _STL::vector<clDataText, ExtAlloc::Allocator<clDataText> >;
