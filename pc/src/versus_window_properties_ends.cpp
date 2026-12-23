// versus_window_properties_ends.cpp -- the destructors of the property windows
#include "versus_build.h"
#include "versus_window_properties.h"
#include "versus_memory_operators.h"

// WProperties::~WProperties. That of WPropertiesBase, 0x5b00, is the compiler's own: it closes the
// list and leaves the vtable alone.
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
