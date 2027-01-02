// state_hash.cpp -- sums up the state of a simulation, all names invented
#include "step_values.h"

namespace Quazal {

// StateHash::StateHash -- starts with a number. The name follows from the class.
StateHash::StateHash(unsigned int value) : m_value(value)
{
}

// StateHash::operator+ -- the sum with a long number, for instance with a time. The name follows from the use.
StateHash StateHash::operator+(unsigned __int64 value) const
{
    return StateHash((m_value + (unsigned int)value) ^ (unsigned int)(value >> 32));
}

// StateHash::operator+ -- the sum with a number of two bytes. The name follows from the use.
StateHash StateHash::operator+(unsigned short value) const
{
    return StateHash(m_value + value);
}

// StateHash::operator+ -- the sum with a number of one byte. The name follows from the use.
StateHash StateHash::operator+(unsigned char value) const
{
    return StateHash(m_value + value);
}

// StateHash::operator+ -- the sum with a long signed number. The name follows from the use.
StateHash StateHash::operator+(__int64 value) const
{
    return StateHash((m_value + (unsigned int)value) ^ (unsigned int)(value >> 32));
}

// StateHash::AddLow -- the same sum with a number of two bytes. The name is invented.
StateHash StateHash::AddLow(unsigned short value) const
{
    return StateHash(m_value + value);
}

// StateHash::AddLow -- the sum with the lower half of a long number. The name is invented.
StateHash StateHash::AddLow(unsigned __int64 value) const
{
    return StateHash(m_value + (unsigned int)value);
}

} // namespace Quazal
