// multibase_object_destructors.cpp -- destructors of object classes with further bases
//
// Each destructor runs UObject::ConditionalDestroy before the members and the parent class
// are destroyed.
#include "../build.h"
#include "../object/object_unmerged.h"
#include "../core/containers.h"
#include "../core/memory_operators.h"
#include "../object/object_destroy.h"

// A second base: one vtable pointer and no destructor. Not identified.
class FObjectBase_c0d18c {
public:
    virtual void VirtualSlot0() = 0;
};

// An object class with one string. It is not identified.
class UObject_c0d198 : public UObject, public FObjectBase_c0d18c {
public:
    virtual ~UObject_c0d198();

    DWORD unk_2c;
    DWORD unk_30;
    FString unk_34;
};

// The parent of the class below. It is not identified.
class UObject_10edc0 : public UObject {
public:
    virtual ~UObject_10edc0();
};

// Two further bases: one vtable pointer each and no destructor. Not identified.
class FObjectBase_bff3bc {
public:
    virtual void VirtualSlot0() = 0;
};

class FObjectBase_bff3b8 {
public:
    virtual void VirtualSlot0() = 0;
};

// An object class with three bases. It is not identified.
class UObject_bff3c8 : public UObject_10edc0, public FObjectBase_bff3bc,
                       public FObjectBase_bff3b8 {
public:
    virtual ~UObject_bff3c8();
};

// UObject_c0d198::~UObject_c0d198
UObject_c0d198::~UObject_c0d198()
{
    ConditionalDestroy();
}

// UObject_bff3c8::~UObject_bff3c8
UObject_bff3c8::~UObject_bff3c8()
{
    ConditionalDestroy();
}
