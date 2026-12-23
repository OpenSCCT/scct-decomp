// static_mesh_instance.cpp -- UStaticMeshInstance: the lighting of one placed mesh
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
    TArray<FStaticMeshLightInfo> Lights;    // 0x28
    INT Unknown34;                            // +0x34
    TArray<UnnamedElement_a7bf30> Colors;    // 0x38
    virtual ~UStaticMeshInstance();
};

// UStaticMeshInstance::~UStaticMeshInstance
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
