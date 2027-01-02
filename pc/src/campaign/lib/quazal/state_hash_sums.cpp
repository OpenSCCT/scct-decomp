// state_hash_sums.cpp -- adds to the sum of the state of a simulation, all names invented
#include "step_values.h"

namespace Quazal {

// StateHash::operator+= -- adds a long number, for instance a time. The name follows from the use.
StateHash StateHash::operator+=(unsigned __int64 value)
{
    *this = *this + value;
    return *this;
}

// StateHash::operator+= -- adds a number. The name follows from the use.
StateHash StateHash::operator+=(unsigned int value)
{
    *this = *this + value;
    return *this;
}

} // namespace Quazal
