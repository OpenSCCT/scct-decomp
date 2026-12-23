// versus_light_map_shape_users.cpp -- takes the addresses of the small functions the shaping of
// light samples calls, from an object without link-time code: they keep the ordinary convention
#define VERSUS_ROTATOR_VECTOR_CALLED   // retail calls the copy out of line
#define VERSUS_VECTOR_SUBTRACT_CALLED   // retail calls the copy out of line
#define VERSUS_VECTOR_TIMES_CALLED   // retail calls the copy out of line
#include "versus_light_map_shape.h"

void Escape(void *);

void UseSmallFunctions()
{
    FVector (FVector::*Difference)(const FVector &) const = &FVector::operator-;
    FVector (FVector::*Product)(FLOAT) const = &FVector::operator*;
    INT (*Floor)(FLOAT) = &appFloor;
    FLOAT (*SquareRoot)(FLOAT) = &appFastSqrt;
    FLOAT (*Greater)(FLOAT, FLOAT) = &Max<FLOAT>;
    FLOAT (*Magnitude)(FLOAT) = &Abs<FLOAT>;
    Escape(&Difference);
    Escape(&Product);
    Escape(&Floor);
    Escape(&SquareRoot);
    Escape(&Greater);
    Escape(&Magnitude);
}
