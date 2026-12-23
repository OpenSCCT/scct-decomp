// versus_object_base_constructors.cpp -- the constructors of the two root classes
#include "versus_build.h"
#include "unreal_types.h"
#include "versus_core_unknown.h"

// The interface under every object: three functions (vtable 0x10c0d768).

// FUnknown::FUnknown
FUnknown::FUnknown()
{
}

class UObject : public FUnknown {
public:
    UObject();
    virtual ~UObject();
};

// UObject::UObject
UObject::UObject()
{
}
