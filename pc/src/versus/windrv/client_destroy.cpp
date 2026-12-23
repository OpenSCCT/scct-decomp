// client_destroy.cpp -- UWindowsClient's destructor
#include "viewport.h"
#include "../core/memory_operators.h"
#include "../object/object_destroy.h"

// UWindowsClient::~UWindowsClient: runs Destroy if nothing has yet.
UWindowsClient::~UWindowsClient()
{
    ConditionalDestroy();
}
