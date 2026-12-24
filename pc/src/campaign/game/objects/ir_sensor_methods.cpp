// ir_sensor_methods.cpp -- AEIRSensor: the infrared beam
#include "../../script/script_frame.h"
#include "ir_sensor.h"

// AEIRSensor::execAdjustScale: script native. Makes the beam reach to a place.
void AEIRSensor::execAdjustScale(FFrame &Stack, void *const Result)
{
    P_GET_VECTOR(End);
    P_FINISH;
    AdjustScale(End);
}

// AEIRSensor::execSetLaser: script native. Switches the beam.
void AEIRSensor::execSetLaser(FFrame &Stack, void *const Result)
{
    P_GET_UBOOL(B);
    P_FINISH;
    SetLaser(B);
}
