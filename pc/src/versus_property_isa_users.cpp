// versus_property_isa_users.cpp -- an ordinary caller of UObject::IsA, linked in as context
//
// Compiled without /GL. Retail calls IsA from such code too, and one caller is enough to hold it to
// the ordinary member convention. The class is the stand-in of versus_property_item_send.cpp.
#include "versus_property_classes.h"

class UCalledObject : public UObject {
public:
    UBOOL CalledIsA(const UClass *Base) const;
};

UBOOL UseCalledIsA(const UCalledObject *Object, const UClass *Base)
{
    return Object->CalledIsA(Base);
}
