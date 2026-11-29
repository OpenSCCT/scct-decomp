// versus_ubi_buffer_owner_destructor.cpp -- destructor of a ubi.com library object that
// owns a block of storage

#include "versus_ubi_owner_base.h"

// The library's release function, declared as the tree and list units declare it.
void __stdcall UbiReleaseNode( void* Node ) throw();

// The copies in the image name different classes, none identified; every name here is
// descriptive and invented.
class UbiBufferOwner : public UbiOwnerBase {
public:
    virtual ~UbiBufferOwner();

    int unk_c;
    void* Buffer;
};

// UbiBufferOwner::~UbiBufferOwner: releases the storage at +0x10 if there is any.
UbiBufferOwner::~UbiBufferOwner()
{
    if ( Buffer != 0 ) {
        UbiReleaseNode( Buffer );
    }
}
