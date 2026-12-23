// versus_magma_stream_users.cpp -- an ordinary caller of the Magma string stream, linked as context
//
// Compiled without /GL. Retail has such callers too (the Magma library), and one is enough to hold
// a function to the ordinary member convention when everything else is generated at link time.

#include "versus_build.h"
#include "versus_magma_text.h"

// UseStream
void UseStream(MagmaString &Text)
{
    MagmaStringStream Stream(2);
    Stream << Text;
    Text.assign("", 1);
    Stream.str();
}
