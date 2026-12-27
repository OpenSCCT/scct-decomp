// level_spawn_actor_link.cpp -- ULevel::SpawnActor as link context
//
// Scaffolding for the link, not part of the units.
#define IsChildOf              IsChildOf_SpawnActor
#define eventPostNetBeginPlay  eventPostNetBeginPlay_SpawnActor
#include "level_actors_spawn_actor.cpp"
