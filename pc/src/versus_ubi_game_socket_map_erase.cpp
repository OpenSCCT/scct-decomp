// versus_ubi_game_socket_map_erase.cpp -- empties a range of the table of sockets in the ubi.com
// library's address service

#include "versus_ubi_config_file.h"

// clGameSocket is a name of the type information; versus_ubi_address_service.h has its members.
class clGameSocket : public virtual ExtAlloc::OverrideAllocOperators {
public:
    ~clGameSocket();
};

// clPointerMap::Erase: deletes the objects of a range, unlinks its elements and counts them.
template <class K, class T>
int clPointerMap<K, T>::Erase( iterator First, iterator Last )
{
    int Erased = 0;

    for ( iterator Position = First; Position != Last && Position != end(); Position++ ) {
        delete ( *Position ).second;
        ( *Position ).second = 0;
        Erased++;
    }
    erase( First, Last );
    return Erased;
}

template class clPointerMap<unsigned char, clGameSocket*>;
