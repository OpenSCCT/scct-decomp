// versus_ubi_shared_pointer.cpp -- the pointer that shares a data list with its copies
//
// clCounted, clCountedBase and the data classes carry their original names (type information).
// The other names are invented.

#include "versus_ubi_call_stl.h"
#include "versus_ubi_message_data.h"

// clCountedBase: how many pointers share an object.
class clCountedBase : public virtual ExtAlloc::OverrideAllocOperators {
public:
    clCountedBase()
        : Count( 0 )
    {
    }

    virtual ~clCountedBase()
    {
    }

    unsigned __int64 AddReference()
    {
        return ++Count;
    }

    unsigned __int64 RemoveReference()
    {
        return --Count;
    }

    unsigned __int64 Count;
};

// clCounted: an object and the number of pointers that share it.
template <class T>
class clCounted : public clCountedBase {
public:
    clCounted( T* InObject )
        : Object( InObject )
    {
    }

    virtual ~clCounted()
    {
        delete Object;
    }

    T* Object;
};

// SharedPointerBase: the count a pointer shares with its copies.
template <class T>
class SharedPointerBase : public virtual ExtAlloc::OverrideAllocOperators {
public:
    SharedPointerBase()
        : Shared( 0 )
    {
    }

    ~SharedPointerBase()
    {
    }

    clCounted<T>* GetShared() const
    {
        return Shared;
    }

    clCounted<T>* Shared;
};

// SharedPointer: a pointer that shares its object with its copies; the last one deletes it.
template <class T>
class SharedPointer : public SharedPointerBase<T> {
public:
    SharedPointer( T* InObject )
    {
        Set( InObject );
    }

    SharedPointer( const SharedPointer& Other )
    {
        *this = Other;
    }

    ~SharedPointer()
    {
        Release();
    }

    void operator=( const SharedPointer& Other )
    {
        if ( Shared != Other.GetShared() ) {
            Release();
            Shared = Other.GetShared();
            AddReference();
            Object = Shared != 0 ? Shared->Object : 0;
        }
    }

    void Set( T* InObject )
    {
        Release();
        Shared = InObject != 0 ? new clCounted<T>( InObject ) : 0;
        AddReference();
        Object = InObject;
    }

    void AddReference()
    {
        if ( Shared != 0 ) {
            Shared->AddReference();
        }
    }

    void Release()
    {
        if ( Shared != 0 && Shared->RemoveReference() <= 0 ) {
            delete Shared;
            Shared = 0;
            Object = 0;
        }
    }

    T* Object;
};

template class SharedPointer<clDataList>;
