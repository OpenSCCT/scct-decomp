// explosion_component.h -- UExplosionComponent
#ifndef CAMPAIGN_GAME_OBJECTS_EXPLOSION_COMPONENT_H
#define CAMPAIGN_GAME_OBJECTS_EXPLOSION_COMPONENT_H

#include "../../object/object.h"

class UClass;
class USound;

// Echelon.ExplosionComponent: 0x7c bytes, 24 virtual functions
class UExplosionComponent : public UObject {
public:
    UClass *explosionClass;  // class<Engine.Emitter>
    BYTE DamageType;  // EDamageType
    FLOAT Damage;
    FLOAT MinRadius;
    FLOAT MaxRadius;
    INT Momentum;
    FLOAT ExplodeTimer;
    FLOAT DbIntensity;
    USound *WaterExplosionSound;
    USound *ExplosionSound;
    USound *LFEEffectSound;
    INT NbWaveBlastObjects;
    USound *WaveBlastSoundL;
    USound *WaveBlastSoundR;
    USound *WaveBlastimpactSoundL;
    USound *WaveBlastimpactSoundR;
    FLOAT FragmentationAngle;
    FLOAT FragmentationSpeed;
    FLOAT WaveBlastDistance;
    FLOAT WaveBlastDelay;
    BYTE MaskingType;  // ESoundMaskingIntensity

    virtual ~UExplosionComponent() { ConditionalDestroy(); }

    DECLARE_LAZY_CLASS_IN(UExplosionComponent, L"Echelon")
};

#endif // CAMPAIGN_GAME_OBJECTS_EXPLOSION_COMPONENT_H
