// versus_save_game_device_placement.cpp -- the class constructor of UPCSaveGameDevice
//
// Only the two functions the unit needs are declared.

void *operator new(unsigned int, void *Storage);     // returns Storage

class UPCSaveGameDevice {
public:
    UPCSaveGameDevice();
    static void InternalConstructor(void *Storage);
};

// 0x212b70: UPCSaveGameDevice::InternalConstructor
void UPCSaveGameDevice::InternalConstructor(void *Storage)
{
    new(Storage) UPCSaveGameDevice;
}

// Scaffolding for the link, not part of the unit.
void Escape(void (*Function)(void *));
void Driver_PCSaveGameDevicePlacement()
{
    Escape(UPCSaveGameDevice::InternalConstructor);
}
