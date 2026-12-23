// stream_users.cpp -- an ordinary caller of the Magma string stream, linked as context

#include "../../build.h"
#include "interface_text.h"

// UseStream
void UseStream(MagmaString &Text)
{
    MagmaStringStream Stream(2);
    Stream << Text;
    Text.assign("", 1);
    Stream.str();
}
