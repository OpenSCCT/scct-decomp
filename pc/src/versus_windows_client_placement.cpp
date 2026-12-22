// versus_windows_client_placement.cpp -- the class constructor of UWindowsClient
//
// Only the two functions the unit needs are declared.

inline void *operator new(unsigned int, void *Storage) { return Storage; }

class UWindowsClient {
public:
    UWindowsClient();
    static void InternalConstructor(void *Storage);
};

// 0x212b80: UWindowsClient::InternalConstructor
void UWindowsClient::InternalConstructor(void *Storage)
{
    new(Storage) UWindowsClient;
}

// Scaffolding for the link, not part of the unit.
void Escape(void (*Function)(void *));
void Driver_WindowsClientPlacement()
{
    Escape(UWindowsClient::InternalConstructor);
}
