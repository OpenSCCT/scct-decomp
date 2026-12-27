// channel_static_constructors.cpp -- registering the network channel classes by type
//
// The channel type numbers are the array indices; the names of the enumerators are descriptive.
#include "../build.h"
#include "../../unreal_types.h"
#include "../engine/engine_globals.h"
#include "../object/object.h"
#include "../core/containers.h"
#include "channels.h"
#include "../object/uclass.h"
#include "../object/uclass_defaults.h"

template <class T> T *GetDefault()
{
    return (T *)T::PrivateStaticClass.GetDefaultObject();
}

// UActorChannel::StaticConstructor
void UActorChannel::StaticConstructor()
{
    ChannelClasses[CHTYPE_Actor] = Class;
    GetDefault<UActorChannel>()->ChType = CHTYPE_Actor;
}

// UControlChannel::StaticConstructor
void UControlChannel::StaticConstructor()
{
    ChannelClasses[CHTYPE_Control] = Class;
    GetDefault<UControlChannel>()->ChType = CHTYPE_Control;
}
