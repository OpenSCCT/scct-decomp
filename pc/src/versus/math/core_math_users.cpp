// core_math_users.cpp -- the inline math that retail also reaches from ordinary callers
// Context for a link, never a unit of its own. The program has one copy of each of these functions,
// and that copy keeps the ordinary convention. The link gives registers of its own to the functions
// beside them, so these have users that it cannot change. Their addresses stand for such users
// here. The names of the types and tables are invented.
#include "core_math.h"

typedef FVector (*FScaleVector)(FLOAT, const FVector &);
typedef FVector (FVector::*FCombineVectors)(const FVector &) const;
typedef FVector (FVector::*FVectorTimes)(FLOAT) const;
typedef FVector (FVector::*FNegateVector)() const;
typedef FLOAT (FVector::*FVectorLength)() const;
typedef UBOOL (FVector::*FVectorTest)() const;
typedef FVector (FRotator::*FRotatorAxis)();

FScaleVector ScaleVector = &operator*;
FCombineVectors CombineVectors[] = {&FVector::operator+, &FVector::operator-};
FVectorTimes VectorTimes = &FVector::operator*;
FNegateVector NegateVector = &FVector::operator-;
FVectorLength VectorLength = &FVector::Size;
FVectorTest VectorTest = &FVector::IsZero;
FRotatorAxis RotatorAxis = &FRotator::Vector;
