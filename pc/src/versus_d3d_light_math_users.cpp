// versus_d3d_light_math_users.cpp -- ordinary callers of Max, Clamp and Abs, as link context
#include "versus_d3d_set_light.h"

FLOAT MaxOf(FLOAT A, FLOAT B) { return Max(A, B); }
FLOAT ClampTo(FLOAT X, FLOAT A, FLOAT B) { return Clamp(X, A, B); }
FLOAT AbsOf(FLOAT A) { return Abs(A); }
FLOAT (*MaxAddress)(const FLOAT, const FLOAT) = &Max<FLOAT>;
FLOAT (*ClampAddress)(const FLOAT, const FLOAT, const FLOAT) = &Clamp<FLOAT>;
FLOAT (*AbsAddress)(const FLOAT) = &Abs<FLOAT>;
