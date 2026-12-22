// versus_windows_viewport_key_name.cpp -- the names of keys as the viewport reports them
#include "versus_windows_viewport.h"

// UWindowsViewport::GetKeyName: the keyboard layout's name of a key.
void UWindowsViewport::GetKeyName(INT Key, FString &Out)
{
    TCHAR Name[64];
    if (!GetKeyNameTextW(MapVirtualKeyW(Key, 0) << 16, Name, 63)) {
        wcsncpy(Name, L"UNKNOWN", 63);
        Name[62] = 0;
    }
    Out = Name;
}
