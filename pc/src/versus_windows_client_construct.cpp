// versus_windows_client_construct.cpp -- UWindowsClient's constructor and destructor
#include "versus_windows_viewport.h"

// UClient's constructor is expanded in the driver's: every client registers itself.
inline UClient::UClient()
{
    GClient = this;
}

// UWindowsClient::UWindowsClient: reserves the atoms of the task-switching hot keys.
UWindowsClient::UWindowsClient()
{
    HotKeyAltEsc = GlobalAddAtomW(L"UnrealAltEsc");
    HotKeyAltTab = GlobalAddAtomW(L"UnrealAltTab");
    HotKeyCtrlEsc = GlobalAddAtomW(L"UnrealCtrlEsc");
    HotKeyCtrlTab = GlobalAddAtomW(L"UnrealCtrlTab");
}

inline void *operator new(unsigned int, void *Storage) { return Storage; }

// Scaffolding for the link, not part of the unit.
void Driver_ClientConstruct(void **Storage)
{
    ::new(Storage[0]) UWindowsClient;
    ::new(Storage[1]) UWindowsClient;
}
