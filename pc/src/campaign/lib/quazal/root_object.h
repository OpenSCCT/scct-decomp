// root_object.h -- the base of the Quazal Net-Z objects that live on the library's own heap
#ifndef CAMPAIGN_QUAZAL_ROOT_OBJECT_H
#define CAMPAIGN_QUAZAL_ROOT_OBJECT_H

#include "memory_manager.h"

namespace Quazal {

// Has no data, only the operators that take and give back memory. The name is invented.
class RootObject {
public:
    static void *operator new(size_t size);                                                 // 0x487b10
    static void *operator new(size_t size, const wchar_t *file, unsigned int line);         // 0x487b30
    static void *operator new[](size_t size);                                               // 0x487b50
    static void *operator new[](size_t size, const wchar_t *file, unsigned int line);       // 0x487b70
    static void operator delete(void *block);                                               // 0x487b90
    static void operator delete[](void *block);                                             // 0x487bb0
    static void operator delete(void *block, const wchar_t *file, unsigned int line);       // 0x487bd0
    static void operator delete[](void *block, const wchar_t *file, unsigned int line);     // 0x487bf0
};

} // namespace Quazal

#endif // CAMPAIGN_QUAZAL_ROOT_OBJECT_H
