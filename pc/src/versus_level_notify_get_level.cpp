// versus_level_notify_get_level.cpp -- the level answering for itself as a network listener
#include "versus_build.h"
#include "versus_level_received_text.h"

// ULevel::NotifyGetLevel
// The caller holds the FNetworkNotify part of the level, so the result steps back to the object.
ULevel *ULevel::NotifyGetLevel()
{
    return this;
}
