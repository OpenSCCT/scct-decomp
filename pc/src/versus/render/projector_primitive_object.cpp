// projector_primitive_object.cpp -- the primitive all projectors share
#include "bsp_light_draw_lists.h"
#include "../actor/projectors.h"

class UProjectorPrimitive : public UObject {
public:
    static UClass PrivateStaticClass;
};

// AProjector::GetPrimitive, virtual slot 44: makes the shared primitive on first use.
UPrimitive *AProjector::GetPrimitive()
{
    static UObject *Primitive;
    if (!Primitive)
        Primitive = ConstructObject(&UProjectorPrimitive::PrivateStaticClass, UObject::GObjTransientPkg);
    return (UPrimitive *)Primitive;
}

// Scaffolding for the link, not part of the unit.
UPrimitive *(AProjector::*GDriverPrimitive)() = &AProjector::GetPrimitive;
