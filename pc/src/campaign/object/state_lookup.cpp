// state_lookup.cpp -- the states of a class by their names
#include "class.h"

// The test that an object is a state, a function of its own here (0x3d8a70).
// VIEW: part of class.h
template<> UState *Cast<UState>(UObject *Src);

// The field with that name of a state or class itself, or 0. The name is invented.
inline UField *FindHashedField(UState *State, FName InName)
{
    for (UField *Field = State->FieldHash[InName.GetIndex() & 127]; Field; Field = Field->HashNext)
        if (Field->GetFName() == InName)
            return Field;
    return 0;
}

// UObject::FindState (0x3d9300): the state of the class with that name, or 0
UState *UObject::FindState(FName InName)
{
    return Cast<UState>(FindHashedField(GetClass(), InName));
}
