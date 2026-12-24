// dynamic_light.h -- AEDynamicLight
#ifndef CAMPAIGN_GAME_OBJECTS_DYNAMIC_LIGHT_H
#define CAMPAIGN_GAME_OBJECTS_DYNAMIC_LIGHT_H

#include "echelon_light.h"

// Echelon.EDynamicLight: 0x374 bytes, 169 virtual functions
class AEDynamicLight : public AELight {
public:

    virtual ~AEDynamicLight() { ConditionalDestroy(); }

    DECLARE_LAZY_CLASS_IN(AEDynamicLight, L"Echelon")
};

#endif // CAMPAIGN_GAME_OBJECTS_DYNAMIC_LIGHT_H
