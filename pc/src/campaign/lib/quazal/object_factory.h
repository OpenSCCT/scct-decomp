// object_factory.h -- makes and deletes duplicated objects
#ifndef CAMPAIGN_QUAZAL_OBJECT_FACTORY_H
#define CAMPAIGN_QUAZAL_OBJECT_FACTORY_H

#include "duplicated_object.h"

namespace Quazal {

// Makes and deletes duplicated objects through their classes. The names are invented.
class ObjectFactory {
public:
    static DuplicatedObject *CreateObject(unsigned int classId);                        // 0x4bc160
    static DuplicatedObject *Create(unsigned int classId);                              // 0x4bc1c0
    static void Delete(DuplicatedObject *object);                                       // 0x4bc1e0
    static DuplicatedObject *Create(DORequest request);                                 // 0x4bc240
};

} // namespace Quazal

#endif // CAMPAIGN_QUAZAL_OBJECT_FACTORY_H
