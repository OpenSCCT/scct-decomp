// versus_cl_extalloc.h -- the base of the ubi.com library's classes with virtual destructors
//
// clExtalloc_Override_Baseclass is named by the type information of the image.

#ifndef VERSUS_CL_EXTALLOC_H
#define VERSUS_CL_EXTALLOC_H

#include "versus_ubi_allocation.h"

// clExtalloc_Override_Baseclass: gives an object a virtual destructor and the library's allocator.
class clExtalloc_Override_Baseclass : public virtual ExtAlloc::OverrideAllocOperators {
public:
    virtual ~clExtalloc_Override_Baseclass()
    {
    }
};

#endif
