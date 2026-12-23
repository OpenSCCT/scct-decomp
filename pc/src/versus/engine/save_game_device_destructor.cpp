// save_game_device_destructor.cpp -- UPCSaveGameDevice::~UPCSaveGameDevice
#include "save_game_device.h"
#include "../core/memory_operators.h"
#include "../object/object_destroy.h"

// UPCSaveGameDevice::~UPCSaveGameDevice
UPCSaveGameDevice::~UPCSaveGameDevice()
{
    ConditionalDestroy();
}
