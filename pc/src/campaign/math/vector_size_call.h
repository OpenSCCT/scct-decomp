// vector_size_call.h -- FVector::Size where retail calls its copy outside the class
#ifndef CAMPAIGN_MATH_VECTOR_SIZE_CALL_H
#define CAMPAIGN_MATH_VECTOR_SIZE_CALL_H

#include "core_math.h"

// VIEW: part of FVector, to be joined with core_math.h. The same function as Size there (0x28df0). Some callers in
// retail call it, and the compiler puts the version of core_math.h in line.
class FVectorSize : public FVector {
public:
    FLOAT SizeOutside() const;
};

#endif // CAMPAIGN_MATH_VECTOR_SIZE_CALL_H
