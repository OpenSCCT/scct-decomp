// known_object_creation.cpp -- makes the copy of an object whose number is known
#include "duplicated_object.h"

namespace Quazal {

// VIEW: part of ObjectFactory, to be joined with the header of that class. The names are invented.
class ObjectFactory {
public:
    static DuplicatedObject *CreateObject(unsigned int classId);
};

// VIEW: the functions of DuplicatedObject that give it its number, to be joined with duplicated_object.h
class NumberedObject : public DuplicatedObject {
public:
    void SetHandle(DOHandle handle) { m_handle = handle; }
    void SetOwner(DOHandle master, Generation generation);                              // 0x484d40: invented name
};

// CreateKnownObject -- makes the object with this number. The name is invented.
DuplicatedObject *CreateKnownObject(DOHandle handle, DOHandle master, Generation generation)
{
    NumberedObject *object = (NumberedObject *)ObjectFactory::CreateObject(handle.GetClassId());
    object->SetHandle(handle);
    object->SetOwner(master, generation);
    return object;
}

} // namespace Quazal
