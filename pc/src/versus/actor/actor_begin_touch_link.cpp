// actor_begin_touch_link.cpp -- AActor::BeginTouch (0x909f0) as link context
//
// The recorded source as it is. Its EndTouch is not finished; that function and the event it raises
// get names of their own here, so that actor/actor_end_touch.cpp can take part in the same link.
#define EndTouch     EndTouch_Unfinished
#define eventUnTouch eventUnTouch_Unfinished
#include "actor_touching.cpp"
