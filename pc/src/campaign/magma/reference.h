// reference.h -- counted references to objects of the Magma library
//
// The names are invented.
#ifndef CAMPAIGN_MAGMA_REFERENCE_H
#define CAMPAIGN_MAGMA_REFERENCE_H

#include "allocator.h"

namespace magma {

// An object that its holders count.
class ReferenceCounted {
public:
    ReferenceCounted() : references(0) {}
    virtual ~ReferenceCounted() {}

    void AddReference() { ++references; }
    void Release()
    {
        if (references <= 1)
            delete this;
        else
            --references;
    }

    DECLARE_MAGMA_ALLOCATION

    unsigned int references;
};

// A pointer that counts its holders in the object it points to.
template <class T>
class Reference {
public:
    Reference() : object(0) {}
    Reference(T *inObject) : object(inObject) { Acquire(); }
    Reference(const Reference &other) : object(other.object) { Acquire(); }
    ~Reference()
    {
        if (object)
            object->Release();
    }

    Reference &operator=(const Reference &other)
    {
        if (other.object != object) {
            if (object)
                object->Release();
            object = other.object;
            Acquire();
        }
        return *this;
    }

    T *operator->() const { return object; }
    T &operator*() const { return *object; }
    bool IsValid() const { return object != 0; }
    bool operator==(const T *other) const { return object == other; }

    T *object;

private:
    void Acquire()
    {
        if (object)
            object->AddReference();
    }
};

} // namespace magma

#endif // CAMPAIGN_MAGMA_REFERENCE_H
