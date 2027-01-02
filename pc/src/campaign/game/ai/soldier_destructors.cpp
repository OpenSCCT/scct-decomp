// soldier_destructors.cpp -- what the compiler makes for the classes ABaseCivilian and ABaseSoldier
#include "../../object/class.h"
#include "ai_controller.h"
#include "base_soldier.h"

// The class registration of ABaseSoldier makes an object in given memory. The compiler then adds the destructors of
// ABaseSoldier (0x59e20) and of its base ABaseCivilian (0x42dc0). The name of this function is invented.
void ConstructBaseSoldier(void *Place)
{
    new (Place) ABaseSoldier;
}
