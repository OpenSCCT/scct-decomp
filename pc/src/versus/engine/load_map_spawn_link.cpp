// load_map_spawn_link.cpp -- ULevel::SpawnActor (0x11a3d0) as link context of LoadMap
//
// The recorded source as it is. The actor's functions it defines beside SpawnActor get names of
// their own here, because LoadMap's file and its context have those functions too.
#define IsProbing              IsProbing_SpawnActor
#define eventPreBeginPlay      eventPreBeginPlay_SpawnActor
#define eventBeginPlay         eventBeginPlay_SpawnActor
#define eventPostBeginPlay     eventPostBeginPlay_SpawnActor
#define eventSetInitialState   eventSetInitialState_SpawnActor
#define eventPostNetBeginPlay  eventPostNetBeginPlay_SpawnActor
#define eventLostChild         eventLostChild_SpawnActor
#define ClearRenderData        ClearRenderData_SpawnActor
#define FindBase               FindBase_SpawnActor
#define GetCylinderExtent      GetCylinderExtent_SpawnActor
#include "../level/level_actors_spawn_actor.cpp"
