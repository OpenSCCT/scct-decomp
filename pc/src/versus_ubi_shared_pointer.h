// versus_ubi_shared_pointer.h -- the ubi.com library's pointer that shares its object with its copies
//
// clCounted and clCountedBase carry their original names (type information). The other names are
// invented.

#ifndef VERSUS_UBI_SHARED_POINTER_H
#define VERSUS_UBI_SHARED_POINTER_H

#include "versus_ubi_allocation.h"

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

    T* GetObject() const
    {
        return Object;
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
            Shared = Other.Shared;
            AddReference();
            Object = Shared != 0 ? Shared->GetObject() : 0;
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

    T* operator->() const
    {
        return Object;
    }

    T* Get() const
    {
        return Object;
    }

    T* Object;
};

#endif
