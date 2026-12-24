// rotation_component.h -- URotationComponent, how an actor turns by itself
#ifndef CAMPAIGN_ENGINE_ROTATION_COMPONENT_H
#define CAMPAIGN_ENGINE_ROTATION_COMPONENT_H

#include "../math/core_math.h"
#include "../object/object.h"

// Engine.RotationComponent: 0x44 bytes, no virtual functions of its own
class URotationComponent : public UObject {
public:
    FRotator RotationRate;          // 0x28
    FRotator DesiredRotation;       // 0x34
    DWORD    bFixedRotationDir : 1; // 0x40
    DWORD    bRotateToDesired : 1;

    DECLARE_LAZY_CLASS_IN(URotationComponent, L"Engine")
};

#endif // CAMPAIGN_ENGINE_ROTATION_COMPONENT_H
