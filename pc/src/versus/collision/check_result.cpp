#include "level_trace_vector.h"
#include "level_trace_types.h"
#include "../math/core_math.h"


FCheckResult::FCheckResult(FLOAT InTime, FCheckResult *InNext)
    : Next(InNext), Actor(0), Location(*GMath_Zero.Vector),
      Normal(*GMath_Zero.Vector), Primitive(0), Time(InTime), Item(-1),
      Material(0), bNonBlocking(0)
{
}
