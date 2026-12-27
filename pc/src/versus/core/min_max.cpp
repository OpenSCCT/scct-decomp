// min_max.cpp -- Min and Max of two numbers, the copies that the program keeps

typedef float FLOAT;

// Unreal Engine 2 Core templates (UnTemplate.h).
template<class T> inline T Max(const T A, const T B) { return (A >= B) ? A : B; }
template<class T> inline T Min(const T A, const T B) { return (A <= B) ? A : B; }

// Out-of-line instantiation of Max<FLOAT>.
template FLOAT Max<FLOAT>(const FLOAT A, const FLOAT B);
// Out-of-line instantiation of Min<FLOAT>.
template FLOAT Min<FLOAT>(const FLOAT A, const FLOAT B);

// Not expressible in C.
