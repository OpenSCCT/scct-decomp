// object_delete.cpp -- how the engine's Magma sources give back their memory
//
// The unit is operator delete of magma/interface/interface_text.h. Only exception clean-up calls it
// out of line.
#include "interface_text.h"

// Scaffolding for the link, not part of the unit.
// The delete runs when the constructor of a new object throws.
class FMagmaThrowing {
public:
    FMagmaThrowing(int InValue);
    int Value;
};
void *Driver_MagmaDelete(int Value)
{
    return new FMagmaThrowing(Value);
}
void *Driver_MagmaDeleteAgain(int Value)
{
    return new FMagmaThrowing(Value + 1);
}
