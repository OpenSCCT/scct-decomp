// core_math_functions.h -- the scalar helpers that some Versus units share
#ifndef VERSUS_MATH_CORE_MATH_FUNCTIONS_H
#define VERSUS_MATH_CORE_MATH_FUNCTIONS_H

#define PI (3.1415926535897932)

// Clamp: X limited to the range Min..Max
template<class T> inline T Clamp(const T X, const T Min, const T Max)
{
    return X < Min ? Min : X < Max ? X : Max;
}

#endif // VERSUS_CORE_MATH_FUNCTIONS_H
