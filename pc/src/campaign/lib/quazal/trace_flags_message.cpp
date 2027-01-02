// trace_flags_message.cpp -- puts a short number into a message, for a data set
#include "message.h"

namespace Quazal {

// WriteShort -- appends the number that the pointer shows. The name is invented.
void WriteShort(Message *message, const unsigned short *value)
{
    *message << *value;
}

} // namespace Quazal
