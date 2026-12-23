// light_map_shape_users.cpp -- takes the addresses of the small functions the shaping of
// light samples calls, from an object without link-time code: they keep the ordinary convention
#include "light_map_shape.h"

void Escape(void *);

// UseSmallFunctions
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
