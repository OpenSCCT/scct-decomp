// wind_maker.h -- UWindMaker, the wind that an actor feels
#ifndef CAMPAIGN_SOFTBODY_WIND_MAKER_H
#define CAMPAIGN_SOFTBODY_WIND_MAKER_H

#include "../math/core_math.h"
#include "../object/object.h"

// Engine.WindMaker: 0x9c bytes
class UWindMaker : public UObject {
public:
    FVector windMin;
    FVector windMax;
    FVector windScale;
    FVector windPan;
    FVector windBlow;
    FVector windSensitivity;
    FVector windTurbulenceSensitivity;
    FVector windMinMaxSensitivity;
    DWORD   dontUseNoise : 1;
    FVector noisedWindBlow;
    FLOAT   noiseSeed;

    virtual ~UWindMaker() { ConditionalDestroy(); }
    virtual void PostEditChange();      // 16: 0x98b60

    DECLARE_LAZY_CLASS_IN(UWindMaker, L"Engine")
};

#endif // CAMPAIGN_SOFTBODY_WIND_MAKER_H
