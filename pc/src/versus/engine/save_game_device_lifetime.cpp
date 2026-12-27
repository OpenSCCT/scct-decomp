// save_game_device_lifetime.cpp -- USaveGameDevice::`scalar deleting destructor',
// USaveGameDevice::~USaveGameDevice, FProfileOperation::FProfileOperation

#include "../build.h"
#include "../core/containers.h"
#include "../core/memory_operators.h"
#include "../object/cache_ids.h"
#include "../object/object.h"
#include "../object/object_destroy.h"
#include "../object/subsystem.h"
enum { INDEX_NONE = -1 };

// Secondary interface base (vtable at +0x28), trivially destructible like FExec.
class FUnnamedInterface3043AC {
public:
    virtual void VirtualSlot0();
};

class USaveGameDevice : public USubsystem, public FUnnamedInterface3043AC {
public:
    virtual ~USaveGameDevice();
    unsigned char Data2C[0x54 - 0x2c];
    FString unk_54;
    FString unk_60;
    unsigned char Data6C[0x74 - 0x6c];
    TArray<FString> unk_74;
    FString unk_80;
};

// USaveGameDevice::~USaveGameDevice
USaveGameDevice::~USaveGameDevice() { ConditionalDestroy(); }

// The serial counter was a global shared by every instance.

inline void *operator new(unsigned int, void *Mem) { return Mem; }

#pragma pack(push, 4)
class FProfileOperation {
public:
    FProfileOperation(INT InValue);
    virtual void VirtualSlot0();
    INT Value;
    QWORD Id;
};
#pragma pack(pop)

#pragma auto_inline(off)
FProfileOperation::FProfileOperation(INT InValue)
    : Value(InValue)
{
    QWORD NewId = GCacheIdCounter++ * 0x100 + 0xe0;
    Id = NewId;
}
#pragma auto_inline(on)

// Scaffolding for the link, not part of the units.
void Use(FProfileOperation *);
void Driver_e62f0(void *A, void *B, INT X, INT Y)
{
    Use(new (A) FProfileOperation(X));
    Use(new (B) FProfileOperation(Y));
}
