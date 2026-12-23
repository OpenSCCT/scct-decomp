// Work item 0205: Versus RVA 0xe6240 and 0xe62f0.
// Class names are neutral (UnnamedClass<vtable RVA>) because no registered
// name identifies these vtables.
#include "../build.h"
#include "../../unreal_containers.h"
#include "../core/memory_operators.h"
#include "../object/cache_ids.h"
#include "../object/object.h"
#include "../object/object_destroy.h"
enum { INDEX_NONE = -1 };

typedef unsigned __int64 QWORD;

// Parent class; its destructor is matched in classes/more_object_destructors.cpp.
class UnnamedClass30D7D8 : public UObject {
public:
    virtual ~UnnamedClass30D7D8();
};

// Secondary interface base (vtable at +0x28), trivially destructible like FExec.
class FUnnamedInterface3043AC {
public:
    virtual void VirtualSlot0();
};

class UnnamedClass304338 : public UnnamedClass30D7D8, public FUnnamedInterface3043AC {
public:
    virtual ~UnnamedClass304338();
    unsigned char Data2C[0x54 - 0x2c];
    FString Field54;
    FString Field60;
    unsigned char Data6C[0x74 - 0x6c];
    TArray<FString> Field74;
    FString Field80;
};

// RVA 0xe6240
UnnamedClass304338::~UnnamedClass304338() { ConditionalDestroy(); }

// RVA 0xe62f0: constructor; this arrives in ESI and the argument in EAX (LTCG).
// The serial counter was a global shared by every instance.

inline void *operator new(unsigned int, void *Mem) { return Mem; }

#pragma pack(push, 4)
class FUnnamedRecord3042CC {
public:
    FUnnamedRecord3042CC(INT InValue);
    virtual void VirtualSlot0();
    INT Value;
    QWORD Id;
};
#pragma pack(pop)

#pragma auto_inline(off)
FUnnamedRecord3042CC::FUnnamedRecord3042CC(INT InValue)
    : Value(InValue)
{
    QWORD NewId = GCacheIdCounter++ * 0x100 + 0xe0;
    Id = NewId;
}
#pragma auto_inline(on)

// Scaffolding for the link, not part of the unit.
void Use(FUnnamedRecord3042CC *);
void Driver_e62f0(void *A, void *B, INT X, INT Y)
{
    Use(new (A) FUnnamedRecord3042CC(X));
    Use(new (B) FUnnamedRecord3042CC(Y));
}
