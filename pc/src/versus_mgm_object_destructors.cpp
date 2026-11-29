// versus_mgm_object_destructors.cpp -- implicit destructor of an MGM object with one member

#include "versus_build.h"
#include "unreal_types.h"

// The parent of the object: its inline virtual destructor leaves the vtable at 0x10c03304.
// Not identified.
class MgmObjectBase_c03304 {
public:
    virtual ~MgmObjectBase_c03304() {}
};

// The member at offset 4, whose destructor is at 0x2a0cd0. Nothing else is known of it.
class MgmMember_2a0cd0 {
public:
    ~MgmMember_2a0cd0();

private:
    DWORD unk_00;
};

// An MGM object that declares no destructor: the compiler writes the one at 0x2a2aa0, which
// destroys the member and then the parent.
class MgmObject_2a2aa0 : public MgmObjectBase_c03304 {
public:
    MgmObject_2a2aa0();

private:
    MgmMember_2a0cd0 unk_04;
};

// MgmObject_2a2aa0::MgmObject_2a2aa0
// guess: the retail constructor of this class is not identified. This definition makes the
// compiler emit the vtable of the class and, with it, the implicit destructor.
MgmObject_2a2aa0::MgmObject_2a2aa0()
{
}
