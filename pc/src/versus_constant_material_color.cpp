// versus_constant_material_color.cpp -- the colour of a constant material that sets none
#include "versus_build.h"
#include "versus_unreal_object.h"
#include "versus_core_math.h"

class UConstantMaterial : public UObject {
public:
    FColor GetColor(FLOAT TimeSeconds);
};

// UConstantMaterial::GetColor
FColor UConstantMaterial::GetColor(FLOAT TimeSeconds)
{
    return FColor(0, 0, 0, 0);
}
