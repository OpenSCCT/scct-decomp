// markup_vectors.cpp -- the assignment of the element positions of a markup document
#include "markup.h"

namespace magma {

// VIEW: part of CMarkup, to be joined with markup.h
class MarkupPositions : public CMarkup {
public:
    // The array of the positions. Its assignment is the one the compiler makes. The name is invented.
    class ElemPosVector : public std::vector<ElemPos, Allocator<ElemPos> > {
    };
};

// FAKEMATCH: the program holds the assignment of the array on its own. This function is not the
// program's: it only makes the compiler write the assignment out.
void EmitElemPosVectorAssignment(MarkupPositions::ElemPosVector &to,
                                 const MarkupPositions::ElemPosVector &from)
{
#pragma inline_depth(0)
    to = from;
#pragma inline_depth()
}

} // namespace magma
