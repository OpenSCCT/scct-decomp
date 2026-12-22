// versus_object_base_constructors.cpp -- the constructors of the two root classes
#include "versus_build.h"
#include "unreal_types.h"

// The interface under every object: three functions (vtable 0x10c0d768).
class FUnknown {
public:
    FUnknown();
    virtual DWORD __stdcall QueryInterface(const struct FGuid &Id, void **Interface);
    virtual DWORD __stdcall AddRef();
    virtual DWORD __stdcall Release();
};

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

