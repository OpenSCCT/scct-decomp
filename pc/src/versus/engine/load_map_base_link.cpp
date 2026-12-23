// load_map_base_link.cpp -- AActor::FindBase as link context of LoadMap
//
// The recorded source as it is. Its inline copy of IsProbing gets a name of its own here, because
// LoadMap's context has that function as retail does, out of line.
#define IsProbing IsProbing_FindBase
#include "../actor/actor_physics.cpp"
