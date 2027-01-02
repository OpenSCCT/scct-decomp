// byte_offsets.cpp -- a place some bytes behind another one, for solver bodies
//
// Retail has one copy for each type. The name of the function and the choice of the type are invented.
#include "array_views.h"
#include "solver_body.h"

template hkSolverBody* hkAddBytes<hkSolverBody>(void* base, int numBytes);
