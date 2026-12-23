// versus_owner_17e670.cpp -- destructor of a class that owns two polymorphic objects
#include "versus_build.h"
#include "versus_memory_operators.h"

// The class whose vtable is at RVA 0x2ff730. Its destructor does nothing but restore that
// vtable.
class UnkType_2FF730 {
public:
    virtual ~UnkType_2FF730() {}
};

// An owned object. Only its virtual destructor, in slot 0, is used here.
class UnkType_17E670_Owned {
public:
    virtual ~UnkType_17E670_Owned();
};

// The class whose vtable is at RVA 0x2ff700.
class UnkType_2FF700 : public UnkType_2FF730 {
public:
    virtual ~UnkType_2FF700();

    UnkType_17E670_Owned *unk_4;
    UnkType_17E670_Owned *unk_8;
};

// UnkType_2FF700::~UnkType_2FF700
// Deletes both owned objects.
UnkType_2FF700::~UnkType_2FF700()
{
    delete unk_4;
    delete unk_8;
}
