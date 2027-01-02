// value_descriptions.cpp -- members of duplicated objects as text
#include "do_handle.h"
#include "quazal_string.h"

namespace Quazal {

// DescribeValue -- the text of a short number. The name is invented.
bool DescribeValue(const unsigned short &value, String *text)
{
    String::Format(text, L"%d", value);
    return true;
}

// DescribeValue -- the class and the number of an object. The name is invented.
bool DescribeValue(const DOHandle &value, String *text)
{
    DOHandle handle = value;
    String::Format(text, L"%s %x", handle.GetClassName(), handle.GetValue());
    return true;
}

} // namespace Quazal
