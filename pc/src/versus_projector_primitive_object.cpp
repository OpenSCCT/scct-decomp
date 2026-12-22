// versus_projector_primitive_object.cpp -- the primitive all projectors share
#include "versus_bsp_light_draw_lists.h"

class UProjectorPrimitive : public UObject {
public:
    static UClass PrivateStaticClass;
};

// Only the one method. It is virtual slot 44, called through nothing here.
class AProjector {
public:
    UObject *GetPrimitive();
};

// AProjector::GetPrimitive, virtual slot 44: makes the shared primitive on first use.
UObject *AProjector::GetPrimitive()
{
    static UObject *Primitive;
    if (!Primitive)
        Primitive = ConstructObject(&UProjectorPrimitive::PrivateStaticClass, GObjTransientPkg);
    return Primitive;
}

// Scaffolding for the link, not part of the unit.
UObject *(AProjector::*GDriverPrimitive)() = &AProjector::GetPrimitive;
