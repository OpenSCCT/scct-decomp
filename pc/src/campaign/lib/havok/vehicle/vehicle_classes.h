// vehicle_classes.h -- the class descriptions of the vehicle parts
//
// Each description carries its class's name in its first member (0x1131c0f4 and on, 0x28 bytes apart). The names of the
// variables add Class to it, which is invented.
#ifndef CAMPAIGN_LIB_HAVOK_VEHICLE_CLASSES_H
#define CAMPAIGN_LIB_HAVOK_VEHICLE_CLASSES_H

#include "../hk_serializable.h"

extern const hkClass hkVehicleFrameworkClass;
extern const hkClass hkDefaultAnalogDriverInputClass;
extern const hkClass hkRaycastVehicleClass;
extern const hkClass hkDefaultSuspensionClass;
extern const hkClass hkDefaultAerodynamicsClass;
extern const hkClass hkDefaultBrakeClass;
extern const hkClass hkDefaultTransmissionClass;
extern const hkClass hkDefaultEngineClass;
extern const hkClass hkDefaultSteeringClass;
extern const hkClass hkVehicleComponentClass;
extern const hkClass hkDefaultWheelsClass;
extern const hkClass hkDefaultChassisClass;
extern const hkClass hkHavokVehicleClass;
extern const hkClass hkDriverInputComponentClass;
extern const hkClass hkExternalVehicleControllerClass;
extern const hkClass hkSuspensionComponentClass;
extern const hkClass hkAerodynamicsComponentClass;
extern const hkClass hkBrakeComponentClass;
extern const hkClass hkTransmissionComponentClass;
extern const hkClass hkEngineComponentClass;
extern const hkClass hkSteeringComponentClass;
extern const hkClass hkWheelsComponentClass;
extern const hkClass hkChassisComponentClass;

#endif // CAMPAIGN_LIB_HAVOK_VEHICLE_CLASSES_H
