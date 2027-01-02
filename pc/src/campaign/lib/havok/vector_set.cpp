// vector_set.cpp -- vector functions that are calls in retail although callers have them inline as well
//
// The names are invented.
#include "hk_math.h"

// Takes the first three numbers from another vector.
void hkVector4::setXyzWithW(const hkVector4& a, hkReal newW)
{
    *this = a;
    (*this)(3) = newW;
}
