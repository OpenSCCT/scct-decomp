// sensor_methods.cpp -- AESensor: states of cameras and turrets
#include "../../script/script_frame.h"
#include "sensor.h"

// AESensor::execEnteredState: script native. Tells the sensor that its state is another now.
void AESensor::execEnteredState(FFrame &Stack, void *const Result)
{
    P_GET_BYTE(NewState);
    P_FINISH;
    EnteredState((eSensorState)NewState);
}
