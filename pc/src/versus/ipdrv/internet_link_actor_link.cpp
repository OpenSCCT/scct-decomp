// internet_link_actor_link.cpp -- AActor's constructor, linked in as context
//
// Never a unit of its own. The body follows the unit initialize-aactor (0x92100).
#include "../script/core_natives.h"
#include "../actor/actor.h"

__declspec(noinline) AActor::AActor()
{
    OctreeBox.Min.X = 1.f;
    OctreeBox.Max.X = 0;
    bMustInitNetChannels = 0;
}
