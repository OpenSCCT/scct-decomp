// properties_ends.cpp -- the destructors of the property windows
#include "../build.h"
#include "properties.h"
#include "../core/memory_operators.h"

// WProperties::~WProperties
WProperties::~WProperties()
{
    MaybeDestroy();
}

// Scaffolding for the link, not part of the units.
inline void *operator new(unsigned int, void *Memory) { return Memory; }
void Driver_PropertiesDestroy(WProperties *A, WPropertiesBase *B, void **Memory, FName *Names,
    WWindow *Owner)
{
    A->WProperties::~WProperties();
    B->WPropertiesBase::~WPropertiesBase();
    new (Memory[0]) WPropertiesBase(Names[0], Owner);
    new (Memory[1]) WPropertiesBase(Names[1], Owner);
}
