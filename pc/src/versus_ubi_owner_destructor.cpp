// versus_ubi_owner_destructor.cpp -- destructor of a ubi.com library object that owns another

#include "versus_ubi_owner_base.h"

// The copies in the image name different classes, none identified; every name here is
// descriptive and invented.
class UbiOwnedPart {
public:
    virtual ~UbiOwnedPart();
};

class UbiOwner : public UbiOwnerBase {
public:
    virtual ~UbiOwner();

    UbiOwnedPart* Part;
};

// UbiOwner::~UbiOwner: deletes the owned object and clears the pointer to it.
UbiOwner::~UbiOwner()
{
    if ( Part != 0 ) {
        delete Part;
    }
    Part = 0;
}
