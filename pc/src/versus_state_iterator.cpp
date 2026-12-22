// versus_state_iterator.cpp -- the step of the iterator over a structure's states
#include "versus_property_classes.h"

class UState : public UStruct {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

// TFieldIterator<UState>::IterateToNext: moves on to the next state of the structure, or of the
// ones it inherits from. noinline stands for the callers this link does not have.
template <> __declspec(noinline) void TFieldIterator<UState>::IterateToNext()
{
    while (Struct) {
        while (Field) {
            if (Field->IsA(UState::StaticClass()))
                return;
            Field = Field->Next;
        }
        Struct = Struct->GetInheritanceSuper();
        if (Struct)
            Field = Struct->Children;
    }
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);

void Driver_States(UStruct **Structs)
{
    for (TFieldIterator<UState> First(Structs[0]); First; ++First)
        Escape(*First);
    for (TFieldIterator<UState> Second(Structs[1]); Second; ++Second)
        Escape(*Second);
}
