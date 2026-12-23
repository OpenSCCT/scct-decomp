// versus_save_game_device_destructor.cpp -- UPCSaveGameDevice::~UPCSaveGameDevice
#include "versus_save_game_device.h"
#include "versus_memory_operators.h"

// UPCSaveGameDevice::~UPCSaveGameDevice
UPCSaveGameDevice::~UPCSaveGameDevice()
{
    ConditionalDestroy();
}
