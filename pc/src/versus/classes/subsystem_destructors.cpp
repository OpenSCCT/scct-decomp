// subsystem_destructors.cpp -- destructor of a subsystem class with a second base
//
// The destructor runs UObject::ConditionalDestroy before the parent class is destroyed.
#include "../build.h"
#include "../object/subsystem_includes.h"
#include "../core/memory_operators.h"
#include "../object/object_destroy.h"

// The second base of the class below: one vtable pointer at 0x28 and no destructor.
// guess: the engine's FExec, which the Campaign USubsystem carries at the same offset.
class FSubsystemBase_c0bae0 {
public:
    virtual void VirtualSlot0() = 0;
};

// A subsystem class that is not identified: its vtables are at 0x10c0ba20 and 0x10c0bae0.
class USubsystem_c0ba20 : public USubsystem, public FSubsystemBase_c0bae0 {
public:
    virtual ~USubsystem_c0ba20();
};

// USubsystem_c0ba20::~USubsystem_c0ba20
USubsystem_c0ba20::~USubsystem_c0ba20()
{
    ConditionalDestroy();
}
