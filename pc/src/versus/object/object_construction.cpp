// object_construction.cpp -- the constructors of the two base classes of every object
//
// Both are written in the class definitions. An array needs them as functions.
#include "object.h"

void Escape(void *);

// Emits UObject::UObject (0x15ca0) and FUnknown::FUnknown (0xcab0); not part of a unit.
void Driver_BaseConstructors()
{
    FUnknown Unknowns[2];
    UObject Objects[2];
    Escape(Unknowns);
    Escape(Objects);
}
