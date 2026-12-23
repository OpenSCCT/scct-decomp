// game_socket_map_erase.cpp -- empties a range of the table of sockets in the ubi.com
// library's address service

#include "address_service.h"
#include "pointer_map_range.h"

template class clPointerMap<unsigned char, clGameSocket*>;
