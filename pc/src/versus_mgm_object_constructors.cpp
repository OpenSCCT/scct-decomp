// versus_mgm_object_constructors.cpp -- constructor of a 24-byte MGM object

#include "versus_build.h"
#include "unreal_types.h"

// The parent of the object: a vtable pointer and a destructor of its own. Not identified.
class MgmObjectBase_2a2920 {
public:
    MgmObjectBase_2a2920() {}
    virtual ~MgmObjectBase_2a2920();
};

// The member at offset 4 of the object. Only its default constructor at 0x2a27f0 is known;
// the object ends at 0x18, so the member is at most 20 bytes.
class MgmMember_2a27f0 {
public:
    MgmMember_2a27f0();

private:
    DWORD unk_00;
    DWORD unk_04;
    DWORD unk_08;
    DWORD unk_0c;
    DWORD unk_10;
};

// The 24-byte object that the creation function at 0x2a29c0 allocates.
class MgmObject_2a2920 : public MgmObjectBase_2a2920 {
public:
    MgmObject_2a2920();

private:
    MgmMember_2a27f0 unk_04;
};

// MgmObject_2a2920::MgmObject_2a2920
MgmObject_2a2920::MgmObject_2a2920()
{
}
