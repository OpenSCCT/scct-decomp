// versus_srp_connection_map_resize.cpp -- growing the hash table from an identifier to a
// connection, instantiated for the ubi.com reliable protocol

#include "versus_srp_endpoint.h"

// The table is instantiated through the map that holds it. The compiler then compiles resize
// before the fill function it calls, as the original's exception states require.
template class _STL::hash_map<unsigned short, SrpConnection*>;
