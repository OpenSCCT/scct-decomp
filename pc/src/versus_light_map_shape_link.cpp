// versus_light_map_shape_link.cpp -- what the shaping of light samples calls, for its link
#define VERSUS_ROTATOR_VECTOR_CALLED   // retail calls the copy out of line
#define VERSUS_VECTOR_SUBTRACT_CALLED   // retail calls the copy out of line
#define VERSUS_VECTOR_TIMES_CALLED   // retail calls the copy out of line
#include "versus_core_math.h"

#include "versus_light_map_shape.h"

// 0x4440 and its rounding form (versus_vd1_item_0060.cpp)
INT appFloor(FLOAT F) { return appTrunc(floor(F)); }
INT appRound(FLOAT F) { return appFloor(F + 0.5f); }

template FLOAT Max(const FLOAT, const FLOAT);
template FLOAT Abs(const FLOAT);

FVector FVector::operator*(FLOAT Scale) const { return FVector(X * Scale, Y * Scale, Z * Scale); }
FVector FVector::operator-(const FVector &V) const { return FVector(X - V.X, Y - V.Y, Z - V.Z); }
