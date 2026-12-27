// upackage_link.cpp -- UPackage::UPackage, linked in as context
//
// Its caller passes `this` in eax, as link-time code generation chose. The function is a unit of
// object/object_create_package.cpp; noinline stands for the callers this link does not have.
#include "object.h"
#include "package.h"


// UPackage::UPackage
__declspec(noinline) UPackage::UPackage() : DllHandle(0) {}
