// poly_init.inl -- FPoly::Init, for the sources that compile it inline (Versus)

#include "core_math.h"

inline void FPoly::Init()
{
    Base = GMath_Zero;
    Normal = GMath_Zero;
    PolyFlags = 0;
    unk_dc = 0;
    NumVertices = 0;
}
