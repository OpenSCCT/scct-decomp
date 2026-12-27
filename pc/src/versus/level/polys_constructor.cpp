// polys_constructor.cpp -- UPolys::UPolys
//
// UPolys::UPolys(). UPolys is a UObject (0x28 bytes) holding TTransArray<FPoly> Element at 0x28:
// the TArray (Data, ArrayNum, ArrayMax) and the transaction Owner at 0x34, which UPolys sets to
// itself. Its deleting destructor and member destructor follow it in retail.

#include "../math/core_math.h"
#include "poly.h"
#include "../object/object.h"
#include "../core/containers.h"
#include "../core/array_construct.h"
typedef unsigned int size_t;

enum EInternal { EC_Internal };
inline void *operator new(size_t Size, EInternal *Mem) { return (void *)Mem; }
inline void operator delete(void *Object, EInternal *Mem) {}

template <class T> class TTransArray : public TArray<T>
{
public:
    TTransArray(UObject *InOwner, INT InNum = 0) : TArray<T>(InNum), Owner(InOwner) {}
    UObject *Owner;
};

class UPolys : public UObject
{
public:
    TTransArray<FPoly> Element;
    __declspec(noinline) UPolys();
    virtual ~UPolys();
    static void InternalConstructor(void *X) { new((EInternal *)X) UPolys; }
};

UPolys::UPolys()
:   Element(this)
{
}

// Scaffolding for the link, not part of the units.
void Driver_ab7c0(void *X) { UPolys::InternalConstructor(X); }
