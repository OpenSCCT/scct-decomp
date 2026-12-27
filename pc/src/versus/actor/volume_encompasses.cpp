// w4_item_0046.cpp -- Versus work item 0046 (AVolume::Encompasses)

#include "../build.h"
#include "../../unreal_types.h"
#include "../core/unknown.h"
#include "../math/core_math.h"
#include "../object/object.h"
#include "../level/primitive.h"
#include "volume.h"

struct FGuid;

class UMaterial;

struct FCheckResult {
    FCheckResult *Next;
    AActor *Actor;
    FVector Location;
    FVector Normal;
    UPrimitive *Primitive;
    FLOAT Time;
    INT Item;
    UMaterial *Material;
    BYTE unk_30[0x8];

    FCheckResult(FLOAT InTime = 0.0f, FCheckResult *InNext = 0);
};

class UModel : public UPrimitive {
public:
    virtual ~UModel();
};

// RVA 0x12eec0: AVolume::Encompasses
UBOOL AVolume::Encompasses(FVector Point)
{
    if (!Brush)
        return 0;

    FCheckResult Hit(1.0f);
    return !Brush->PointCheck(Hit, this, Point, GMath_Zero, 0);
}

// Scaffolding for the link, not part of the unit.
UBOOL Driver_12eec0(AVolume *V, FVector P, INT Mode)
{
    switch (Mode) {
    case 0:
        return V->Encompasses(P);
    case 1:
        return V->Encompasses(P) + 1;
    case 2:
        return V->Encompasses(P) + 2;
    case 3:
        return V->Encompasses(P) + 3;
    default:
        return V->Encompasses(P) + 4;
    }
}
