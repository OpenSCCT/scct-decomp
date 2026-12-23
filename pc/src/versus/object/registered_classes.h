// registered_classes.h -- the classes of a package as its registrar sees them
#ifndef VERSUS_OBJECT_REGISTERED_CLASSES_H
#define VERSUS_OBJECT_REGISTERED_CLASSES_H

#include "class_registration.h"
#include "object.h"

inline void *operator new(unsigned int, void *Storage) { return Storage; }

// A class that another package registers; this one only derives from it.
#define DECLARE_BASE_CLASS(type, base) \
    class type : public base { public: static UClass PrivateStaticClass; }

// A class that this package registers.
#define DECLARE_REGISTERED_CLASS(type, base) \
    class type : public base { \
    public: \
        static UClass PrivateStaticClass; \
        static void InternalConstructor(void *Storage); \
    }

#endif
