// versus_stream_position_link.cpp -- a stream position made outside the link-time objects
//
// Linked in as context, compiled without /GL. It is what shows the link that code it cannot see
// also uses the initial conversion state, std::fpos::_Stz, as the C++ library DLL does.
#include <iosfwd>

std::streampos MakeStreamPosition(std::streamoff Offset)
{
    return std::streampos(Offset);
}
