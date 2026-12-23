// light_map_shape_link.cpp -- what the shaping of light samples calls, for its link
#include "../math/core_math.h"

#include "light_map_shape.h"

// 0x4440 and its rounding form (core/platform_windows_s_rand.cpp)
INT appFloor(FLOAT F) { return appTrunc(floor(F)); }
INT appRound(FLOAT F) { return appFloor(F + 0.5f); }

template FLOAT Max(const FLOAT, const FLOAT);
template FLOAT Abs(const FLOAT);

