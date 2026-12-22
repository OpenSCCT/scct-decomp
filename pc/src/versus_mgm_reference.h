// versus_mgm_reference.h -- counted references to Magma objects
#ifndef VERSUS_MGM_REFERENCE_H
#define VERSUS_MGM_REFERENCE_H

#include "versus_shared_object.h"

// Invented name: a pointer that counts its holders in the object it points to.
template <class T>
class MgmReference {
public:
    MgmReference() : Object(0) {}
    MgmReference(T *InObject) : Object(InObject) { Acquire(); }
    MgmReference(const MgmReference &Other) : Object(Other.Object) { Acquire(); }
    ~MgmReference() { Release(); }

    MgmReference &operator=(const MgmReference &Other)
    {
        if (Other.Object != Object) {
            Release();
            Object = Other.Object;
            Acquire();
        }
        return *this;
    }

    T *operator->() const { return Object; }

    T *Object;

private:
    void Acquire()
    {
        if (Object)
            ++Object->references;
    }

    void Release()
    {
        if (Object) {
            if (Object->references <= 1)
                delete Object;
            else
                --Object->references;
        }
    }
};

#endif
