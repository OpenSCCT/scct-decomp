// versus_core_unknown.h -- FUnknown, the interface at the head of every object's virtual table
#ifndef VERSUS_CORE_UNKNOWN_H
#define VERSUS_CORE_UNKNOWN_H

#include "unreal_types.h"

struct FGuid;

// Three __stdcall methods in the order of a COM interface.
class FUnknown {
public:
    virtual DWORD __stdcall QueryInterface(const FGuid &RefIID, void **InterfacePtr);
    virtual DWORD __stdcall AddRef();
    virtual DWORD __stdcall Release();
};

#endif // VERSUS_CORE_UNKNOWN_H
