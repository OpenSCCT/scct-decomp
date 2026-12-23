// constant_material_color.cpp -- the colour of a constant material that sets none
#include "../build.h"
#include "../object/object_unmerged.h"
#include "../math/core_math.h"

class UConstantMaterial : public UObject {
public:
    FColor GetColor(FLOAT TimeSeconds);
};

// UConstantMaterial::GetColor
FColor UConstantMaterial::GetColor(FLOAT TimeSeconds)
{
    return FColor(0, 0, 0, 0);
}
