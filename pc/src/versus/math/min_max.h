// min_max.h -- the small templates that every module uses
#ifndef VERSUS_MATH_MIN_MAX_H
#define VERSUS_MATH_MIN_MAX_H

template<class T> inline T Abs(const T A) { return A >= (T)0 ? A : -A; }
template<class T> inline T Min(const T A, const T B) { return A <= B ? A : B; }
template<class T> inline T Max(const T A, const T B) { return A >= B ? A : B; }
template<class T> inline T Square(const T A) { return A * A; }

template<class T> inline void Exchange(T &A, T &B)
{
    const T Temp = A;
    A = B;
    B = Temp;
}

#endif // VERSUS_MATH_MIN_MAX_H
