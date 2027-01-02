// fvec_copies.cpp -- D3DX 9: out-of-line copies of functions from the compiler's header fvec.h
//
// The library object holds them because its code used them. UseVectorHelpers is scaffolding: it only makes the
// compiler write the copies, and it has no counterpart in the game.

#include <fvec.h>

// UseVectorHelpers: scaffolding, see above.
F32vec4 UseVectorHelpers(const F32vec4 &four, const F32vec1 &one)
{
    F32vec1 root = rsqrt(one);
    return rcp_nr(four) * F32vec4(_mm_shuffle_ps(root, root, 0));
}
