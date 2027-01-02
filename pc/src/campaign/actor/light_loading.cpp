// light_loading.cpp -- ALight: what is worked out when a map is loaded
#include "lights.h"

// VIEW: part of ALight, to be joined with lights.h.
class ALightLoading : public ALight {
public:
    virtual void PostLoad();        // slot 8
};

// ALight::PostLoad: remembers whether the light has zones of its own and brings its distances in order. The name is
// that of Versus.
void ALightLoading::PostLoad()
{
    AActor::PostLoad();
    VirtualSlot167();
    bHasZoneList = 0;
    for (DWORD i = 0; i < 4; i++) {
        if (ZoneList[i]) {
            bHasZoneList = 1;
            break;
        }
    }
    if (DiffuseRadius < 100.0f)
        DiffuseRadius = 100.0f;
    if (LightSet != LS_Selective)
        SpecularRadius = DiffuseRadius;
    else
        SpecularRadius = SpecularRadius < 100.0f ? 100.0f : SpecularRadius;
    if (DiffuseRadius > SpecularRadius)
        MaxDistance = DiffuseRadius;
    else
        MaxDistance = SpecularRadius;
}
