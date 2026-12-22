// versus_skeletal_channel_notify.cpp -- switching a channel's notifies on and off
#include "versus_skeletal_pose_types.h"

// EnableChannelNotify: switches a channel's notifies on or off.
UBOOL USkeletalMeshInstance::EnableChannelNotify(INT Channel, UBOOL bEnable)
{
    if (!ValidateAnimChannel(Channel))
        return 0;
    Channels(Channel).bNotifyDisabled = !bEnable;
    return 1;
}

// Scaffolding for the link, not part of the unit.
void Driver_ChannelNotify(USkeletalMeshInstance *Instance, INT First, INT Second)
{
    Instance->EnableChannelNotify(First, Second);
    Instance->EnableChannelNotify(Second, First);
}
