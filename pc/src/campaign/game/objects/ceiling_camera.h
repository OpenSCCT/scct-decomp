// ceiling_camera.h -- AECeilingCamera
#ifndef CAMPAIGN_GAME_OBJECTS_CEILING_CAMERA_H
#define CAMPAIGN_GAME_OBJECTS_CEILING_CAMERA_H

#include "base_cam.h"

// EchelonIngredient.ECeilingCamera: 0x508 bytes, 193 virtual functions
class AECeilingCamera : public AEBaseCam {
public:

    virtual ~AECeilingCamera() { ConditionalDestroy(); }

    // Replaced functions of the base classes.
    virtual void SetSensorRotation(const FRotator &NewRotation);

    DECLARE_LAZY_CLASS_IN(AECeilingCamera, L"EchelonIngredient")
};

#endif // CAMPAIGN_GAME_OBJECTS_CEILING_CAMERA_H
