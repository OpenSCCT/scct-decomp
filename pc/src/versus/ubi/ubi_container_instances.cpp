// ubi_container_instances.cpp -- members of the ubi.com library's lists of owned objects

#include "owned_list.h"

// An owned object: its destructor is a function of its own and its storage goes back
// through the library's release function. The copies in the image name different types,
// none identified.
class UbiOwnedObject {
public:
    ~UbiOwnedObject();
    static void operator delete( void* Object )
    {
        UbiReleaseNode( Object );
    }

    int unk_0;
};

// TUbiOwnedList<UbiOwnedObject>::RemoveFirst, RemoveLast and both Erase members
template class TUbiOwnedList<UbiOwnedObject>;
