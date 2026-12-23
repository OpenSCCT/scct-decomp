// versus_windows_client_destroy.cpp -- UWindowsClient's destructor
#include "versus_windows_viewport.h"
#include "versus_memory_operators.h"

// UWindowsClient::~UWindowsClient: runs Destroy if nothing has yet.
UWindowsClient::~UWindowsClient()
{
    ConditionalDestroy();
}
