// context_variable_members.cpp -- the members of the variables that have a value of their own in every context
#include "context_variable_class.h"
#include "list.h"
#include "net_time.h"

namespace Quazal {

// The number of a station, as the variable of Station.cpp keeps it. Only its size and its base class are known.
// VIEW: DOHandle with its base class and its destructor, to be joined with do_handle.h
class StationNumber : public RootObject {
public:
    StationNumber() : m_value(0) {}
    StationNumber(const StationNumber &other) : m_value(other.m_value) {}
    ~StationNumber() {}

    StationNumber &operator=(const StationNumber &other)
    {
        m_value = other.m_value;
        return *this;
    }

private:
    unsigned int m_value;           // +0x00
};

// What the other variables point to. Nothing else is known.
struct Value1;
struct Value2;
struct Value5;

template class PseudoGlobalVariable<StationNumber>;
template class PseudoGlobalVariable<Value2 *>;
template class PseudoGlobalVariable<Value5 *>;
template class PseudoGlobalVariable<Time>;
template class PseudoGlobalVariable<List<Value1 *> >;

} // namespace Quazal
