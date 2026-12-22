// versus_actor_channel_received_bunch_link.cpp -- link context of UActorChannel::ReceivedBunch
//
// The shared callees as they are. UStruct::IsChildOf is an inline member function that the
// source of ReceivedBunch defines itself, so the copy in the shared file gets another name here.
#define IsChildOf   IsChildOf_ActorChannelLink
#include "versus_actor_channel_link.cpp"
