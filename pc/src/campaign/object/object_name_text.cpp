// object_name_text.cpp -- the name of an object as text
#include "object.h"

// UObject::GetName: the text of the object's name in the ring of buffers.
const TCHAR *UObject::GetName() const
{
    return *Name;
}
