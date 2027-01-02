// module_keys.cpp -- tells somebody which modules of the library the program uses
#include "pseudo_global_variable.h"

namespace Quazal {

// Hears of the modules. Nothing in the program makes one. The names are invented.
class ModuleListener : public RootObject {
public:
    virtual ~ModuleListener();                                                          // slot 0
    virtual void unk_slot_1();
    virtual void unk_slot_2();
    virtual void unk_slot_3();
    virtual void unk_slot_4();
    virtual void OnModule(const unsigned int *key, unsigned int number) = 0;                   // slot 5
};

extern PseudoGlobalVariable<ModuleListener *> g_moduleListener;                         // 0x1131b2b0: invented name

// NoteModule -- passes the number of a module on. The name is invented.
void NoteModule(const unsigned int *key, unsigned int number)
{
    if (g_moduleListener.Get() != 0) {
        g_moduleListener.Get()->OnModule(key, number);
    }
}

} // namespace Quazal
