// client_new_viewport.cpp -- UWindowsClient's viewport factory
#include "viewport.h"

// UWindowsClient::NewViewport: creates a viewport that belongs to this client.
UViewport *UWindowsClient::NewViewport(FName Name)
{
    return new(this, Name) UWindowsViewport();
}
