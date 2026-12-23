// versus_mgm_counted.h -- counted references to Magma objects
#ifndef VERSUS_MGM_COUNTED_H
#define VERSUS_MGM_COUNTED_H

// Class and member names are invented.

// An object that its holders count: vtable at VA 0x10be0b90.
class MgmReferenceCounted {
public:
    MgmReferenceCounted() : References(0) {}
    virtual ~MgmReferenceCounted() {}

    void AddReference() { ++References; }
    void Release()
    {
        if (References <= 1)
            delete this;
        else
            --References;
    }

    unsigned References;
};

// A pointer that counts its holders in the object it points to.
template <class T>
class MgmReference {
public:
    MgmReference() : Object(0) {}
    MgmReference(T *InObject) : Object(InObject) { Acquire(); }
    MgmReference(const MgmReference &Other) : Object(Other.Object) { Acquire(); }
    ~MgmReference()
    {
        if (Object)
            Object->Release();
    }

    MgmReference &operator=(const MgmReference &Other)
    {
        if (Other.Object != Object) {
            if (Object)
                Object->Release();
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
            Object->AddReference();
    }
};

#endif
