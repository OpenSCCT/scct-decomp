// Work item 0376: Versus RVA 0xa4620 and 0xa46b0.
// 0xa4620 is the destructor of the class whose deleting destructor is
// @delete_UStaticMeshInstance@8 at 0xa45f0 (the published neighbour), so it is
// taken to be UStaticMeshInstance::~UStaticMeshInstance. 0xa46b0 is the
// TArray destructor for its array member at +0x28. Retail built this unit with
// /GL and linked with /LTCG: both array destructors take `this` on the stack.
// Lights uses the 20-byte record read by UpdateStaticMeshLighting.
#include "static_mesh_arrays.h"
#include "../core/memory_operators.h"
#include "../object/object.h"
#include "../object/object_destroy.h"

enum { INDEX_NONE = -1 };

// Element of the +0x38 array (unidentified).
struct UnnamedElement_a7bf30
{
    INT unk_0[4];
    ~UnnamedElement_a7bf30();
};

class UStaticMeshInstance : public UObject
{
public:
    TArray<FStaticMeshLightInfo> Lights;      // +0x28, destructor 0xa46b0
    INT Unknown34;                            // +0x34
    TArray<UnnamedElement_a7bf30> Colors;     // +0x38, destructor 0x17bf30
    virtual ~UStaticMeshInstance();
};

// RVA 0xa4620
UStaticMeshInstance::~UStaticMeshInstance()
{
    ConditionalDestroy();
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_a4620(UStaticMeshInstance *P)
{
    P->UStaticMeshInstance::~UStaticMeshInstance();
}
